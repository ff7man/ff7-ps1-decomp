#!/usr/bin/env python3
"""The compiler decomp-permuter calls (see tools/permute.py).

    python tools/permute_cc.py INPUT.c OUTPUT.o NAME TARGET LIKE

INPUT.c is compiled the way LIKE (a file of src/) is built, NAME is linked
at its address in the game (tools/match.py), and OUTPUT.o holds just its
words: the permuter compares the game's words with these, so symbol names
and addresses no longer differ where the code does not. With INPUT.c given
as `-`, the game's own words for NAME are written instead (target.o).
"""
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402
import psyq  # noqa: E402


def words_object(words, name, out):
    fd, s = tempfile.mkstemp(suffix='.s')
    os.close(fd)
    try:
        Path(s).write_text('.set noreorder\n.section .text\n.globl {0}\n{0}:\n'.format(name)
                           + ''.join(f'.word 0x{w:08X}\n' for w in words), encoding='utf-8')
        done = subprocess.run([psyq.PREFIX + 'as', '-EL', '-march=r3000', '-mabi=32', '-o', out, s],
                              capture_output=True, text=True)
        if done.returncode:
            sys.exit(done.stderr)
    finally:
        os.unlink(s)


def _restore_gte(src):
    text = Path(src).read_text(encoding='utf-8')
    if '__perm_gte_' not in text:
        return None
    text = re.sub(r'^(?:void|s32)\s+__perm_gte_\w+\(\);\s*$', '', text, flags=re.M)
    text = re.sub(r'\(?([^\s()=;{}]+(?:\s*->\s*[^\s()=;{}]+|\.[A-Za-z_]\w*|\[[^\[\]]+\])*)\)?\s*=\s*__perm_(gte_(?:cfc2n?|mfc2n?))\(([^()]*)\)\)?', r'\2(\3, \1)', text)
    text = re.sub(r'\(?([^\s()=;{}]+(?:\s*->\s*[^\s()=;{}]+|\.[A-Za-z_]\w*|\[[^\[\]]+\])*)\)?\s*=\s*__perm_(gte_(?:copyn?))\(([^()]*)\)\)?', r'\2(\1, \3)', text)
    text = re.sub(r'\(?([^\s()=;{}]+(?:\s*->\s*[^\s()=;{}]+|\.[A-Za-z_]\w*|\[[^\[\]]+\])*)\)?\s*=\s*__perm_(gte_swcopy)\(([^()]*)\)\)?', r'\2(\3, \1)', text)
    text = re.sub(r'\(?([^\s()=;{}]+(?:\s*->\s*[^\s()=;{}]+|\.[A-Za-z_]\w*|\[[^\[\]]+\])*)\)?\s*=\s*__perm_(gte_(?:stopz_r|stotz_r))\(\)\)?', r'\2(\1)', text)
    text = re.sub(r'__perm_(gte_adv18_c)\(&\s*\(?([^(),]+)\)?,\s*&\s*\(?([^(),]+)\)?\)', r'\1(\2, \3)', text)
    text = text.replace('__perm_gte_', 'gte_')
    fd, tmp = tempfile.mkstemp(suffix='.c')
    os.close(fd)
    Path(tmp).write_text('#include "gte.h"\n' + text, encoding='utf-8')
    return tmp


def _linked_fast(funcs, relocs, name, address, target, rodata, symbols):
    start, words = funcs[name]
    words = list(words)
    end = start + 4 * len(words)
    base = address - start
    mine = [r for r in relocs if start <= r[0] < end]
    for i, (off, kind, sym) in enumerate(mine):
        k = (off - start) // 4
        w = words[k]
        if sym == '.text':
            s = base
        elif sym == '.rodata':
            if rodata is None:
                raise KeyError('.rodata (where it goes is not known)')
            s = rodata
        else:
            s = symbols.get(sym)
            if s is None:
                m = re.search(r'_?([0-9A-Fa-f]{8})$', sym)
                s = int(m.group(1), 16) if m else None
            if s is None:
                raise KeyError(sym)
        if kind == 'R_MIPS_26':
            target_addr = s + ((w & 0x03FFFFFF) << 2)
            words[k] = (w & 0xFC000000) | ((target_addr >> 2) & 0x03FFFFFF)
        elif kind == 'R_MIPS_HI16':
            lo = next((o for o, t, s2 in mine[i + 1:] if t == 'R_MIPS_LO16' and s2 == sym), None)
            low = match.sext16(words[(lo - start) // 4] & 0xFFFF) if lo is not None else 0
            value = s + ((w & 0xFFFF) << 16) + low
            words[k] = (w & 0xFFFF0000) | (((value + 0x8000) >> 16) & 0xFFFF)
        elif kind == 'R_MIPS_LO16':
            words[k] = (w & 0xFFFF0000) | ((s + match.sext16(w & 0xFFFF)) & 0xFFFF)
        elif kind == 'R_MIPS_GPREL16':
            words[k] = (w & 0xFFFF0000) | ((s + match.sext16(w & 0xFFFF) - match.GP) & 0xFFFF)
        else:
            raise KeyError(kind)
    return words


def main():
    src, out, name, target, like = sys.argv[1:6]
    meta_arg = Path(sys.argv[6]) if len(sys.argv) > 6 else Path(out).parent / 'meta.json'
    meta = json.loads(meta_arg.read_text(encoding='utf-8')) if meta_arg.exists() else None

    if src == '-':
        if meta is not None:
            words_object(meta['want'], name, out)
        else:
            _, want = match.original(name, target)
            words_object(want, name, out)
        return

    src_text = Path(src).read_text(encoding='utf-8')
    if 'inline_fn' in src_text or re.search(r'\bvolatile\s+[^\n;]*\bnew_var\d*\b', src_text):
        sys.exit('rejected illegal permuter candidate')

    tmp = _restore_gte(src)
    try:
        if meta is not None:
            funcs, relocs, _, _ = match.compiled(tmp or src, like=like, rodata_pad=meta['rodata_pad'])
            rodata = meta['rodata_addr']
        else:
            (funcs, relocs, _, _), rodata = match.compiled_alone(tmp or src, name, target, like)
    except psyq.Failed as e:
        sys.exit(str(e)[-2000:])
    finally:
        if tmp and os.path.exists(tmp):
            os.unlink(tmp)
    if name not in funcs:
        sys.exit(f'{name} not compiled')
    try:
        if meta is not None:
            got = _linked_fast(funcs, relocs, name, meta['address'], target, rodata, meta['symbols'])
        else:
            address, _ = match.original(name, target)
            got = match.linked(funcs, relocs, name, address, target, rodata)
    except KeyError as e:
        sys.exit(f'unknown symbol or relocation {e}')
    words_object(got, name, out)


if __name__ == '__main__':
    main()
