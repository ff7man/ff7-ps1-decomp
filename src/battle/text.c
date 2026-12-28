#include "common.h"
#include "battle/decls.h"

/* Declared here otherwise than in the other files (tools/work.py). */
void func_801B0000(void);
void func_801B0050(s32);
extern s16 D_800F7DDE;
void func_800A1158(void);
extern struct { u8 a; u8 pad[0x67]; } D_800F842F[];
extern u8 D_80163790[];
extern u8 D_800F6B94;
extern u16 D_800F7DCE;
extern u16 D_80163616;
extern u16 D_800F5E6C[][0x1A];
void func_801B0490(s32);
s32 func_800A23E0(s32 arg0);
s32 func_800AF65C(void);
void func_800A4540(void);

void func_800A1158(void) {
    s32 i;
    s32 j;
    s32 r;
    s32 v;
    s32 t;
    s32 a;
    s32 m;
    s32 sel;
    u16 last;
    u16 *flags;
    u16 *in;
    u16 *q;
    s32 mask;
    void (*f1)(void);
    void (*f2)(s32);
    void (*cb)(void);

    for (j = 0; j < 4; j++) {
        D_80163790[j] = D_8009CBDC[j];
    }
    sel = D_800707BC;
    D_80062F14 = -1;
    D_801517B8 = 0;
    q = &D_8016376A;
    *q = D_800707BE[0];
    i = 0;
    if (sel != 0xFFFF) {
        do {
            i++;
            mask = 0xFFFFFFF;
            flags = D_800F83C6;
            in = &D_8016376A;
            D_80062F54 = sel;
            D_800707BE[0] = 0;
            cb = NULL;
            if (i != 1) {
                f1 = func_800B33A4;
                do {
                    cb = func_800A3354;
                } while (0);
                f2 = func_801B0490;
            } else {
                f1 = func_800B30E4;
                f2 = func_801B0050;
            }
            func_80014578(6, 0x801C0000, 0);
            do {
                func_800145BC(cb);
            } while (0);
            func_80015CA0(0x801C0000, 0x801B0000);
            f2(sel);
            D_800F83D0[0] &= 0xFFFD;
            for (j = 0; j < 10; j++) {
                D_801636C0[j].v = v = D_800F83E0[j].a & mask;
                D_801636C4[j].v = v;
                D_800F5BC6[j].a |= 0xF;
            }
            f1();
            for (j = 4; j < 10; j++) {
                if (D_800F842F[j].a != 0xFF) {
                    func_800A4B3C(j, D_800F842F[j].a);
                }
                D_800F5BE3[j].a = D_801636BC[j].a;
            }
            for (j = 0; j < 3; j++) {
                if (D_800F5BBA[j].a != 0) {
                    func_800A7254(0, j, 6, 0);
                }
            }
            last = D_8016375A;
            *flags = 0;
            func_800A345C();
            do {
                a = 7;
                if (D_800F83C6[0] & 0x25) {
                    a = 1;
                }
                r = func_800A23E0(a);
                D_800F7DDE = -1;
                for (j = 0; j < 10; j++) {
                    D_801636C0[j].v = D_800F83E0[j].a & mask;
                }
                func_800A3354();
                func_800AFECC();
                func_800A72C8(2);
                while (func_800AF65C() != 0) {
                }
                func_800A56B0(0xA);
                for (j = 0; j < 3; j++) {
                    D_800F5E6A[j][0] = D_800F5E68[j].a;
                }
                for (j = 0; j < 10; j++) {
                    D_801636C0[j].v = v = D_800F83E0[j].a & mask;
                    D_801636C4[j].v = v;
                }
                func_800A345C();
                func_800A72C8(2);
                func_800A4540();
                func_800A4480();
                if (D_800F7DDE != -1) {
                    r = 0;
                }
                for (j = 0; j < 3; j++) {
                    if (D_800F5E6C[j][0] != D_800F8408[j].a) {
                        func_800A7254(0, j, 0xC, 0xF);
                    }
                    D_800F5E6C[j][0] = D_800F8408[j].a;
                }
                m = *flags & 0xFFDD;
                *flags = m;
                do {
                } while (0);
                v = ~D_800F7DCE;
                t = D_8016375A;
                t = t & v;
                if (!(t & 0xF)) {
                    *flags = m | 0x22;
                } else if (!(t & 0x3F0)) {
                    *flags = m | 0x20;
                }
                if ((*in & 2) && *(volatile s32 *)&D_8009D260[2] == 0) {
                    *flags |= 0x30;
                    D_800707BE[0] |= 2;
                    *(u16 *)((u8 *)in - 0x146) &= 0xFFF7;
                }
                if ((D_800F83D0[0] & 4) && D_800F6B9B[0] == D_800F6B94) {
                    t = D_8016375A & last & 0x3F0;
                    if ((last & 0x3F0) == t || t == 0 || func_800A4954() == 0) {
                        last = D_8016375A;
                    } else {
                        break;
                    }
                }
            } while (!(D_800F83C6[0] & 8) && (D_800F83C6[0] == 0 || r == 0));
            if ((D_8016376A & 0x40) && (*flags & 4)) {
                *flags = (*flags & 0xFFFB) | 2;
            }
            sel = 0xFFFF;
            if (!(D_800F83C6[0] & 0x1E)) {
                sel = D_80163616;
                if (D_8016376A & 0x40) {
                    sel = ((s32 (*)(void))func_800A35F8)();
                }
            }
        } while (sel != 0xFFFF);
    }
    func_80014578(8, 0x801C0000, 0);
    func_800145BC(func_800A3354);
    func_80015CA0(0x801C0000, 0x801B0000);
    func_801B0000();
    for (j = 0; j < 4; j++) {
        D_8009CBDC[j] = D_80163790[j];
    }
    D_8009C560 = 1;
}

INCLUDE_ASM("../asm/us/battle/nonmatchings/text", func_800A1798);

void func_800A22C0(s32 arg0) {
    s32 i;

    if (D_800E7A38 != -1) {
        if (D_800E7A38 == arg0) {
            return;
        }
        for (i = 0; i < 0x40; i++) {
            if (D_800F6934[i].a == 6 && D_800F6934[i].c == D_800E7A38) {
                break;
            }
        }
        if (i == 0x40) {
            D_800F5BE2[D_800E7A38][0] += 1;
            func_800A56B0(D_800E7A38);
            func_800A7254(0, D_800E7A38, 0, 0);
        }
    }
    D_800E7A38 = arg0;
}

void func_800A23BC(s32 arg0) {
    if (D_800E7A38 == arg0) {
        D_800E7A38 = -1;
    }
}

s32 func_800A23E0(s32 arg0) {
    s32 loop;
    s32 i;
    s32 j;
    u8 *p;
    s32 idx;
    E8s *dst;
    s8 *p92e;
    A23E0Obj *obj;
    s32 flag;
    u32 flags;
    s32 arg;
    s32 neg1;
    s32 pad[2];

    neg1 = -1;
    p92e = D_800F692E;
    dst = (E8s *)(p92e - 2);
    do {
        loop = 0;
        i = 0;
        if (arg0 > 0) {
            p = &D_800F6B94;
            do {
                D_800F7DBA = i;
                if (*p != D_800F6B9B[i]) {
                    for (j = 0; j < 0x40; j++) {
                        if (D_800F6934[j].a == i && D_800F6934[j].b == *p) {
                            E8s *q = dst + 1;
                            *dst = q[j];
                            D_800F6934[j].a = 0xFF;
                            break;
                        }
                    }
                    (*p)++;
                    if (j != 0x40) {
                        idx = *p92e;
                        if (idx == neg1) {
                            break;
                        }
                        if (idx != 3) {
                            if (D_800F83E8[idx].a == neg1) {
                                break;
                            }
                            if (i > 0 && (D_800F83E0[idx].a & 1)) {
                                break;
                            }
                            if (i >= 5) {
                                if (D_800F5BBA[idx].a == 0) {
                                    E8s *q = (E8s *)(p92e + 0x206);
                                    q[idx] = *(E8s *)(p92e - 2);
                                    break;
                                }
                                func_800A22C0(idx);
                            }
                        }
                        if (D_800F692F == neg1) {
                            flag = 0;
                            arg = 0;
                            if (idx >= 4) {
                                obj = (A23E0Obj *)D_800F5BF0[idx].a;
                                flags = D_800F83E0[idx].a;
                                if (flags & 0x80) {
                                    if (!(obj->f9A & 1)) {
                                        flag = 1;
                                    }
                                }
                                if (flags & 0x800000) {
                                    flag = 1;
                                }
                                if (flag) {
                                    arg = obj->f94;
                                }
                            }
                            if (D_800F83E0[idx].a & 0x400000) {
                                break;
                            }
                            if (flag) {
                                func_800A3E98(idx, 2, 0x20, func_800B11B4(arg), 0);
                            } else if (D_800F83E4[idx][0] & 0x10) {
                                func_800A32C0(1);
                                func_800A6000(idx, 1, 2);
                                if (D_800F6B96 == D_800F6B9D) {
                                    func_800A22C0(idx);
                                }
                                loop = 1;
                            }
                        } else {
                            if (D_800F83D0[0] & 8) {
                                s32 k;
                                for (k = 0; k < 3; k++) {
                                    func_800A7254(0, k, 4, 0);
                                }
                            }
                            if (idx < 3 && dst->a >= 5 && (D_800F83E0[idx].a & 0x800000)) {
                                *((u8 *)dst + 3) = func_800A4CA8(idx);
                                *(u16 *)((u8 *)dst + 4) = 0;
                                *(u16 *)((u8 *)dst + 6) = 0;
                                func_800B1304(idx, 6);
                            }
                            func_800A1798(&D_800F692C);
                        }
                        func_800A61D4();
                        break;
                    }
                }
                i++;
                p++;
            } while (i < arg0);
        }
    } while (loop != 0);
    if (i == arg0) {
        func_800A22C0(-1);
    }
    return i == arg0;
}

void func_800A283C(void) {
    u32 i;
    u32 start;
    s32 k;

    k = 0;
    for (i = 0, start = 0; i < 0x6D; i++) {
        if (i == start) {
            D_800F38AC[k] = i;
            k++;
        }
        if (D_800A0098[i] == 0x1F) {
            start = i + 1;
        }
    }
}

void func_800A2894(void) {
    s32 i;
    u16 *p;

    i = 0;
    p = &D_800F7DE2;
    for (; i < 3; i++) {
        if (D_800F840C[i].a == 0x1E61 && !(D_800F5BE0[i].b[0] & 0x80)) {
            if ((*p)++ < 0x40) {
                D_800F5BE0[i].b[0] |= 0x80;
                func_800A3E98(i, 1, 1, 0, 0);
            }
        }
    }
}

void func_800A2974(void) {
    u16 sp10;
    s32 a;
    s32 b;
    s32 r;
    s32 d;
    s32 t;
    BtlB0F04 *p;

    sp10 = 0;
    a = M2C_FIELD(D_80063014, s32 *, 0x20C);
    b = M2C_FIELD(D_80063014, s32 *, 0x208);
    r = 0x31;
    if (a != -1) {
        p = (BtlB0F04 *)&D_800F5F44[a];
        if (func_800B0F04(p, 0x80, 1, 0) != 0xFFFF) {
            if (!(D_800F5BE1[b].a & 1)) {
                t = M2C_FIELD(D_80063014, s32 *, 0x254) - 0x28;
                d = M2C_FIELD(D_80063014, s32 *, 4) - t;
                if (D_800F5BC5[M2C_FIELD(D_80063014, s32 *, 0) * 0x44] == 4 && d < 0x64) {
                    d = 0x64;
                }
                sp10 = func_800B0F04(p, 0x80, 0, (d << 9) / 100);
                if (sp10 == 0xFFFF) {
                    r = 0x30;
                } else {
                    func_800A7254(0, M2C_FIELD(D_80063014, s32 *, 0), 3, sp10);
                    r = 0x2F;
                    D_800F5BE1[b].a |= 1;
                }
            }
        }
    }
    func_800B0FFC(M2C_FIELD(D_80063014, s32 *, 0), r, 1, &sp10);
}

void func_800A2B28(s32 arg0) {
    if (arg0 & 1) {
        M2C_FIELD(D_80063014, s32 *, 0x90) |= 0x80;
    }
    if (arg0 & 2) {
        M2C_FIELD(D_80063014, s32 *, 0x90) |= 0x40;
    }
    if (arg0 & 8) {
        M2C_FIELD(D_80063014, s32 *, 0x90) |= 4;
    }
    if (arg0 & 0x10) {
        M2C_FIELD(D_80063014, s32 *, 0x90) |= 0x800;
    }
    if (arg0 & 0xE0) {
        M2C_FIELD(D_80063014, s32 *, 0xE8) = (arg0 >> 5) * 10;
    }
}

INCLUDE_RODATA("../asm/us/battle/nonmatchings/text", D_800A0098);

INCLUDE_RODATA("../asm/us/battle/nonmatchings/text", D_800A0108);

INCLUDE_RODATA("../asm/us/battle/nonmatchings/text", D_800A010C);

INCLUDE_RODATA("../asm/us/battle/nonmatchings/text", jtbl_800A0120);
