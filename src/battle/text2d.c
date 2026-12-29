#include "common.h"
#include "battle/decls.h"

/* Declared here otherwise than in the other files (tools/work.py). */
void func_800E53C8(s32 arg0);
extern u8 D_8009C84E;
extern u16 D_8009C862[];
extern u8 D_800F33A6;

INCLUDE_ASM("../asm/us/battle/nonmatchings/text2d", func_800E4C08);

void func_800E5358(void) {
    s32 i;
    s32 v;

    for (i = 0; i < 3; i++) {
        v = (D_800F338C[i] >> ((u8) D_800F5764 + 1)) & 0xF;
        D_80163774[i] = D_800F332C[i][(1 - v) & 0xF];
    }
}

void func_800E53C8(s32 arg0) {
    s32 i;
    u8 *p;
    u8 pad[8];

    i = 6;
    p = &D_800F33A6;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    D_800F5760 = 0xA;
    D_800F5764 = 2;
    D_800F33AA = 0;
    switch (D_8009C84E) {
    case 1:
        arg0 = 3;
        break;
    case 2:
        arg0 = 6;
        break;
    case 3:
        arg0 = 9;
        break;
    case 4:
        arg0 = 0xA;
        break;
    }
    D_800F5774 = 0;
    i = 0;
    if (arg0 > 0) {
        do {
            if ((D_8009C862[0] >> i) & 1) {
                D_80163B70[D_800F5774] = i;
                D_800F5774++;
            }
            i++;
        } while (i < arg0);
    }
}

s32 func_800E54EC(void) {
    if (D_800F33A0 == 0) {
        return 0;
    }
    if (D_800F33AA == D_800F5774) {
        return 2;
    }
    return 1;
}

void func_800E5530(void) {
    s16 x;
    s32 i;
    s16 col;
    s32 j;
    s32 v;
    u8 *b;
    s32 e;
    s32 n;
    s32 m;
    s32 w;
    u8 *r;
    s32 k;
    u8 t;
    u8 pad[8];

    x = 0xA0 - D_800F5774 * 0x10;
    func_80028930(x, 3, D_800F5774 << 5, 0x32);
    for (i = 0; i < D_800F5774; i++) {
        j = 0;
        do {
            e = D_80163B70[i];
            b = (u8 *)D_800F33B0;
            r = (u8 *)(e * 16 + (s32)b);
            v = D_800F338C[i];
            if (v < 0) {
                v += 3;
            }
            t = r[(j - (v >> 2)) & 0xF];
            switch (t) {
            case 2:
                col = 0xA0;
                break;
            case 1:
                col = 0xC0;
                break;
            case 0:
                col = 0xE0;
                break;
            }
            k = ((u16)D_800F338C[i] & 3) * 4 - 0xC;
            func_80028CA0((s16)(x + i * 0x20), (s16)(j * 0x10 + k), col, 0x40, 0x20, 0x10, 0xB, 0);
            j++;
        } while (j < 5);
    }
    func_80026A34(0, 1, 0x5F, 0);
    func_800D9BF4(0x1B);
    n = D_800F5774;
    i = 0;
    if (n > 0) {
        m = n;
        do {
            if ((&D_800F33A0)[i] == 0) {
                D_800F338C[i] += 1;
            } else if ((u16)D_800F338C[i] & 3) {
                D_800F338C[i] += 1;
            }
            i++;
        } while (i < m);
    }
    w = D_800F5760 & 0xFF;
    if (w != 0) {
        D_800F5760 = w - 1;
    }
    if ((D_80062D7C & 0x20) && (D_800F5760 & 0xFF) == 0 && D_80062D99 == 0) {
        (&D_800F33A0)[D_800F33AA] = 1;
        if (D_800F33AA < D_800F5774) {
            t = D_800F33AA + 1;
            D_800F33AA = t;
            if (t == D_800F5774) {
                func_800BB9FC(0x1E3);
            }
        }
    }
}

void func_800E5814(void) {
    s32 i;

    for (i = 0; i < D_800F5774; i++) {
        D_80163778[i] = D_800F33B0[D_80163B70[i]][(2 - D_800F338C[i] / 4) & 0xF];
    }
}

void func_800E58B0(void) {
    D_800F3468 = 0;
    D_800F5760 = 0xA;
}

void func_800E58CC(void) {
    s32 i;
    u32 *src;

    src = (u32 *) 0x801B0000;
    for (i = 0; i < 3; i++) {
        D_800F5778[D_80163604 * 3 + i] = src[D_80163600 * 21 + i * 7 + D_80163604];
    }
}

u8 func_800E593C(void) {
    return D_800F381C[D_80163604];
}

s32 func_800E5960(s32 arg0) {
    s32 var_v0;

    var_v0 = arg0;
    if (var_v0 < 0) {
        var_v0 = -var_v0;
    }
    return var_v0;
}

void func_800E5978(void) {
    BtlRect16 r;
    s32 sp20;
    s32 i;
    s32 j;
    s32 n;
    s32 v;
    s32 idx;
    s32 col; s32 a; s32 b; s32 y; s32 q; s32 prod; s32 rem; s32 dy; void *p0;
    u32 val;
    volatile BtlSprt *p_ot;
    volatile BtlSprt *volatile *pp;

    switch ((u8)D_800F57D4) {
    case 0:
        D_8009D2FC = D_80163604 + 1;
        func_80026F44(0x10, 8, (s32)D_800F346C, 7);
        func_80026F44(0x2E, 0x1C, (s32)D_800F3478, 7);
        val = D_8009D2F8 + (D_8009D2F9 << 8) + (D_8009D2FA << 16) + (D_8009D2FB << 24);
        func_80026F44(0xB0, 0xC, (s32)D_800F3490, 5);
        func_80028E00(0xF0, 0x1C, val, 0xA, 7);
        break;
    case 1:
        n = D_80163604 + 1;
        sp20 = 0xA0 - (n << 4);
        func_80028930(sp20, 3, n << 5, 0x32);
        for (i = 0; i < n; i++) {
            for (j = 0; j < 4; j++) {
                pp = &D_80062F24;
                idx = func_800E5960((j - (v = D_800F3808[i] / 8 + 1)) % 3);
                col = (s32)D_800F5778[i * 3 + idx] >> 24;
                y = j << 5;
                p0 = (void *)*pp;
                q = col / 5;
                gte_copyn(b, q);
                prod = b * 5;
                gte_use(q);
                rem = col - prod;
                gte_use(prod);
                a = rem << 5;
                gte_use(b);
                dy = (((u16)D_800F3808[i] & 7) << 2) - 0x34;
                y += dy;
                b <<= 5;
                func_80046960(p0);
                func_80046870((void *)*pp, 1);
                D_80062F24->x = sp20 + (i << 5);
                gte_use(y); gte_use(y); gte_use(y); gte_use(y); gte_use(y); gte_use(y); D_80062F24->y = y;
                D_80062F24->u = a;
                gte_use(b); gte_use(b); gte_use(b); gte_use(b); gte_use(b); gte_use(b); gte_use(b); gte_use(b); gte_use(b); D_80062F24->v = b;
                D_80062F24->w = 0x20;
                D_80062F24->h = 0x20;
                gte_use(col); gte_use(col); gte_use(col); gte_use(col); D_80062F24->clut = func_80046634(0x120, D_800F3450[col] + 0x1E0);
                p_ot = *pp;
                *(volatile BtlSprt **)pp = p_ot + 1;
                
                func_80046794((s32 *)D_80062FC4, (s32 *)p_ot);
            }
        }
        r.x = 0;
        r.y = 0;
        r.w = 0x100;
        r.h = 0x100;
        ((void (*)(s32, s32, s32, BtlRect16))func_80026A34)(0, 1, 0x58, r);
        func_800D9BF4(0x1C);
        for (i = 0; i < n; i++) {
            if (D_800F381C[i] == 0) {
                D_800F3808[i] += 1;
            } else if (D_800F3808[i] & 7) {
                D_800F3808[i] += 1;
            }
        }
        if (D_800F5760 != 0) {
            D_800F5760--;
        }
        if ((D_80062D7C & 0x20) && D_800F5760 == 0 && D_80062D99 == 0) {
            D_800F381C[D_80163604] = 1;
            func_800BB9FC(0x1E3);
        }
        break;
    case 2:
        func_80026F44(0xA0 - (func_80026B70((M2C_UNK *)D_800F34A6) / 2), 0x16, (s32)D_800F34A6, D_800F1998 & 7);
        break;
    case 3:
        func_80026F44(0x89, 0x1C, (s32)D_800F34E8, 7);
        a = func_800E5960((1 - D_800F3808[D_80163604] / 8) % 3);
        func_80026F44(0x55, 0xC, (s32)(D_800F34E8 + 0x20 + (((BtlS4 *)D_800F5778)[D_80163604 * 3 + a].b[3] << 5)), D_800F1998 & 7);
        break;
    case 5:
        func_80026F44(0xA0 - (func_80026B70((M2C_UNK *)D_800F34BC) / 2), 0xC, (s32)D_800F34BC, D_800F1998 & 7);
        break;
    }
}
