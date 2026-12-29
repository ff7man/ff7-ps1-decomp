#!/usr/bin/env python3
"""Let decomp-permuter look for a form of a function that matches.

    python tools/permute.py WORK.c NAME [--target main] [--minutes 10] [--jobs 8] [--stack-diffs]

WORK.c is a work file of tools/work.py (its own declarations, then the
function) that compiles but does not match yet. This sets up
build/us/permute/TARGET/NAME/ for decomp-permuter
(https://github.com/simonlindholm/decomp-permuter, cloned to
$FF7_TOOLCHAIN/decomp-permuter): base.c is the work file with decls.h and
the headers expanded, `M2C_SFIELD` turned into named structs pycparser can
read, and compile.sh compiles a candidate as the function's file is built
and links it at its game address (tools/permute_cc.py), so only real
differences count. The permuter runs for --minutes; when it finds a form
that matches, its function replaces the one in WORK.c (written to
WORK.permuted.c) for `tools/work.py diff/put`.
"""
import argparse
import json
import os
import re
import shutil
import signal
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import auto_decomp as ad  # noqa: E402
import match  # noqa: E402
import psyq  # noqa: E402
import work  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
PERMUTER = psyq.TOOLS / 'decomp-permuter'


def sfield_structs(text, tag):
    """`M2C_SFIELD(expr, T *, off)` -> `((SF_tag_n *)(expr))->v`, with
    `typedef struct { s8 pad[off]; T v; } SF_tag_n;` lines to put first."""
    out, defs, seen = [], [], {}
    i = 0
    while True:
        at = text.find('M2C_SFIELD(', i)
        if at < 0:
            out.append(text[i:])
            break
        out.append(text[i:at])
        j, depth, args, cur = at + len('M2C_SFIELD('), 1, [], ''
        while depth:
            c = text[j]
            if c == '(':
                depth += 1
            elif c == ')':
                depth -= 1
                if depth == 0:
                    break
            if c == ',' and depth == 1:
                args.append(cur)
                cur = ''
            else:
                cur += c
            j += 1
        args.append(cur)
        expr, typ, off = (a.strip() for a in args)
        key = (typ, off)
        if key not in seen:
            seen[key] = f'SF_{tag}_{len(seen)}'
            elem = typ[:-1].strip() if typ.endswith('*') else typ
            pad = f's8 pad[{off}]; ' if off not in ('0', '0x0') else ''
            defs.append(f'typedef struct {{ {pad}{elem} v; }} {seen[key]};')
        out.append(f'(((({seen[key]} *)({expr}))->v))')
        i = j + 1
    return ''.join(out), defs


def rename_clean_new_vars(function):
    """Rename clean initialized perm_temp_for_expr locals (new_var, new_var2, ...)
    to tmp, tmp2, ... when they are not volatile and not already used."""
    names = sorted(set(re.findall(r'\bnew_var\d*\b', function)),
                   key=lambda s: (len(s), s))
    if not names:
        return function
    used = set(re.findall(r'\b[A-Za-z_]\w*\b', function))
    idx = 0
    for name in names:
        if re.search(rf'\bvolatile\b[^\n;]*\b{re.escape(name)}\b', function):
            continue
        while True:
            cand = 'tmp' if idx == 0 else f'tmp{idx + 1}'
            idx += 1
            if cand not in used:
                used.add(cand)
                break
        function = re.sub(rf'\b{re.escape(name)}\b', cand, function)
    return function


def stop_tree(proc):
    """Stop the permuter and its worker processes. Killing only the permuter
    leaves its workers running, holding our output pipe open, so a caller
    reading it (tools/permute_all.py) would wait for ever."""
    if os.name == 'nt':
        subprocess.run(['taskkill', '/F', '/T', '/PID', str(proc.pid)], capture_output=True)
    else:
        os.killpg(proc.pid, signal.SIGKILL)
    proc.wait()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('work', type=Path)
    ap.add_argument('name')
    ap.add_argument('--target', default='main')
    ap.add_argument('--minutes', type=float, default=10)
    ap.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    ap.add_argument('--stack-diffs', action='store_true',
                    help="count differences in stack offsets (the permuter ignores them by default, so a function "
                         "whose only difference is a stack slot or the order of stack stores scores 0 at once)")
    args = ap.parse_args()
    ad.use(args.target)
    found = work.where(args.name)
    if found is None:
        sys.exit(f'{args.name} is not an INCLUDE_ASM of src/{args.target}/')
    src = found[0]
    # One folder per target: spells share function names (func_801B0748...).
    out = ROOT / 'build' / 'us' / 'permute' / args.target / args.name
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)

    path, mine, body, proto = work.standalone(args.work, args.name)
    text = path.read_text(encoding='utf-8')
    text, defs = sfield_structs(text, args.name[-8:])
    # Stub gte.h macros for pycparser when -DPERMUTER is active (common.h skips gte.h under PERMUTER).
    gte_h = ROOT / 'include' / 'gte.h'
    gte_stubs = []
    if gte_h.exists():
        out_map = {
            'gte_cfc2': ('n, v', '((v) = __perm_gte_cfc2(n))', 's32'),
            'gte_mfc2': ('n, v', '((v) = __perm_gte_mfc2(n))', 's32'),
            'gte_mfc2n': ('n, v', '((v) = __perm_gte_mfc2n(n))', 's32'),
            'gte_cfc2n': ('n, v', '((v) = __perm_gte_cfc2n(n))', 's32'),
            'gte_copy': ('r, x', '((r) = __perm_gte_copy(x))', 's32'),
            'gte_copyn': ('r, x', '((r) = __perm_gte_copyn(x))', 's32'),
            'gte_swcopy': ('p, off, v, r, x', '((x) = __perm_gte_swcopy(p, off, v, r))', 's32'),
            'gte_stopz_r': ('v', '((v) = __perm_gte_stopz_r())', 's32'),
            'gte_stotz_r': ('v', '((v) = __perm_gte_stotz_r())', 's32'),
            'gte_adv18_c': ('a, b', '(__perm_gte_adv18_c(&(a), &(b)))', 'void'),
        }
        seen_gte = set()
        for m in re.finditer(r'^#define\s+(gte_\w+)\(([^)]*)\)', gte_h.read_text(encoding='utf-8'), re.M):
            gname, gargs = m.group(1), m.group(2)
            if gname in seen_gte:
                continue
            seen_gte.add(gname)
            if gname in out_map:
                margs, mbody, ret = out_map[gname]
                gte_stubs.append(f'{ret} __perm_{gname}();')
                gte_stubs.append(f'#define {gname}({margs}) {mbody}')
            else:
                gte_stubs.append(f'void __perm_{gname}();')
                gte_stubs.append(f'#define {gname}({gargs}) __perm_{gname}({gargs})')
    text = re.sub(r'^\s*#include\s+"gte\.h"\s*$', '', text, flags=re.M)
    inject = defs + gte_stubs
    if inject:
        text = text.replace('#include "common.h"\n', '#include "common.h"\n' + '\n'.join(inject) + '\n', 1)
    pre = out / 'pre.c'
    pre.write_text(text, encoding='utf-8')
    env = dict(os.environ, TMPDIR=tempfile.gettempdir())
    base = subprocess.run([str(psyq.CPP), '-undef', '-P', '-DPERMUTER', '-Dmips', '-D__GNUC__=2',
                           '-I', str(ROOT / 'include'), '-I', str(ROOT / 'src'), str(pre)],
                          capture_output=True, text=True, env=env)
    if base.returncode:
        sys.exit(base.stderr)
    (out / 'base.c').write_text(base.stdout, encoding='utf-8')
    python = Path(sys.executable).as_posix()
    cc = (ROOT / 'tools' / 'permute_cc.py').as_posix()
    like = src.as_posix()
    # Precompute symbols, original words, and rodata placement once so permute_cc.py
    # never spawns nm or scans asm/ on every candidate iteration.
    address, want = match.original(args.name, args.target)
    rodata_orig = match.rodata_address(args.name, args.target)
    rodata_pad = match.rodata_pad(like, rodata_orig)
    rodata_addr = None if rodata_orig is None else rodata_orig - rodata_pad
    meta = {
        'address': address,
        'want': want,
        'rodata_addr': rodata_addr,
        'rodata_pad': rodata_pad,
        'symbols': match.symbols(args.target),
    }
    meta_path = out / 'meta.json'
    meta_path.write_text(json.dumps(meta), encoding='utf-8')
    subprocess.run([sys.executable, cc, '-', str(out / 'target.o'), args.name, args.target, like], check=True)
    (out / 'compile.sh').write_text(
        f'#!/bin/sh\n"{python}" "{cc}" "$1" "$3" {args.name} {args.target} "{like}" "{meta_path.as_posix()}"\n',
        encoding='utf-8', newline='\n')
    (out / 'settings.toml').write_text(
        f'func_name = "{args.name}"\ncompiler_type = "gcc"\n'
        f'objdump_command = "{Path(psyq.PREFIX).as_posix()}objdump -drz -m mips:3000"\n\n'
        '[weight_overrides]\n'
        'perm_inline = 0\n'
        'perm_var_cond_block = 0\n'
        'perm_pad_var_decl = 0\n'
        'perm_alias_array = 0\n'
        'perm_refer_to_var = 0\n'
        'perm_float_literal = 0\n'
        'perm_commutative = 25\n'
        'perm_Empty_stmt = 0\n'
        'perm_empty_stmt = 15\n'
        'perm_sameline = 10\n'
        'perm_chain_assignment = 15\n'
        'perm_reorder_stmts = 20\n'
        'perm_reorder_decls = 20\n',
        encoding='utf-8')
    print(f'permuting {args.name} in {out} for {args.minutes} minutes', flush=True)
    # The permuter preprocesses base.c again with a `cpp` from PATH: GCC 2.6.3's.
    run_env = dict(os.environ, TMPDIR=tempfile.gettempdir(),
                   PATH=str(psyq.CPP.parent) + os.pathsep + os.environ.get('PATH', ''))
    run = subprocess.Popen([sys.executable, str(PERMUTER / 'permuter.py'), str(out), '-j', str(args.jobs),
                            '--stop-on-zero'] + (['--stack-diffs'] if args.stack_diffs else []),
                           cwd=PERMUTER, env=run_env, start_new_session=os.name != 'nt')
    try:
        run.wait(timeout=args.minutes * 60)
    except subprocess.TimeoutExpired:
        stop_tree(run)
    results = sorted(out.glob('output-*'), key=lambda p: int(p.name.split('-')[1]))
    if not results:
        print('nothing better found')
        return
    best = results[0]
    score = int(best.name.split('-')[1])
    print(f'best score {score}: {best}')
    found_c = (best / 'source.c').read_text(encoding='utf-8')
    m = re.search(rf'^[A-Za-z_][\w \*]*?\b{args.name}\(.*\)\s*\{{$', found_c, re.M)
    if m is None:
        return
    function = work.body_of_text(found_c[m.start():]) if hasattr(work, 'body_of_text') else found_c[m.start():]
    # Restore __perm_gte_* stubs back to gte_* macros.
    function = re.sub(r'\(?([^\s()=;{}]+(?:\s*->\s*[^\s()=;{}]+|\.[A-Za-z_]\w*|\[[^\[\]]+\])*)\)?\s*=\s*__perm_(gte_(?:cfc2n?|mfc2n?))\(([^()]*)\)\)?', r'\2(\3, \1)', function)
    function = re.sub(r'\(?([^\s()=;{}]+(?:\s*->\s*[^\s()=;{}]+|\.[A-Za-z_]\w*|\[[^\[\]]+\])*)\)?\s*=\s*__perm_(gte_(?:copyn?))\(([^()]*)\)\)?', r'\2(\1, \3)', function)
    function = re.sub(r'\(?([^\s()=;{}]+(?:\s*->\s*[^\s()=;{}]+|\.[A-Za-z_]\w*|\[[^\[\]]+\])*)\)?\s*=\s*__perm_(gte_swcopy)\(([^()]*)\)\)?', r'\2(\3, \1)', function)
    function = re.sub(r'\(?([^\s()=;{}]+(?:\s*->\s*[^\s()=;{}]+|\.[A-Za-z_]\w*|\[[^\[\]]+\])*)\)?\s*=\s*__perm_(gte_(?:stopz_r|stotz_r))\(\)\)?', r'\2(\1)', function)
    function = re.sub(r'__perm_(gte_adv18_c)\(&\s*\(?([^(),]+)\)?,\s*&\s*\(?([^(),]+)\)?\)', r'\1(\2, \3)', function)
    function = function.replace('__perm_gte_', 'gte_')
    function = rename_clean_new_vars(function)
    decls, _ = work.split_work(args.work.read_text(encoding='utf-8'), args.name)
    result = args.work.with_suffix('.permuted.c')
    lines = ['#include "common.h"', f'#include "{args.target}/decls.h"', ''] + defs + decls + ['', function.rstrip()]
    cand_text = '\n'.join(lines) + '\n'

    def count_true_diffs(src_path):
        try:
            (funcs, relocs, _, _), ro = match.compiled_alone(src_path, args.name, args.target, src)
            if args.name not in funcs:
                return None
            got = match.linked(funcs, relocs, args.name, address, args.target, ro)
            return sum(1 for a, b in zip(got, want) if a != b) + abs(len(got) - len(want))
        except Exception:
            return None

    orig_diffs = count_true_diffs(args.work)
    fd_c, tmp_c = tempfile.mkstemp(suffix='.c')
    os.close(fd_c)
    try:
        Path(tmp_c).write_text(cand_text, encoding='utf-8')
        new_diffs = count_true_diffs(Path(tmp_c))
    finally:
        if os.path.exists(tmp_c):
            os.unlink(tmp_c)

    if new_diffs is None or (orig_diffs is not None and new_diffs > orig_diffs):
        print(f'discarded candidate (true diffs {new_diffs} > orig {orig_diffs})')
        return
    result.write_text(cand_text, encoding='utf-8')
    print(f'{"matches" if new_diffs == 0 else "closer"} ({new_diffs} diffs): {result}')


if __name__ == '__main__':
    main()
