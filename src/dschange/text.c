#include "common.h"
#include "dschange/decls.h"

INCLUDE_ASM("../asm/us/dschange/nonmatchings/text", func_800A0000);

static inline void ds_init_disp(s32 w, s32 h, u8 r, u8 g, u8 b) {
    s32 t;
    s32 dy;

    dy = -(h != 0x1E0) & 0xF0;
    while ((t = func_800484A8()) == -1) {
        func_8003CEDC(0);
    }
    if (t != 0) {
        while (func_80048540(1) != 0) {
        }
    }
    func_80043938(1);
    ((void (*)(DsDrawEnv *, s32, s32, s32, s32))func_80043814)(&D_800A15E4[0], 0, 0, w, h);
    func_800438D4(&D_800A169C[0], 0, dy, w, h);
    ((void (*)(DsDrawEnv *, s32, s32, s32, s32))func_80043814)(&D_800A15E4[1], 0, dy, w, h);
    func_800438D4(&D_800A169C[1], 0, 0, w, h);
    D_800A169C[1].isrgb24 = 0;
    D_800A169C[0].isrgb24 = 0;
    D_800A169C[0].isinter = D_800A169C[1].isinter = (h == 0x1E0);
    D_800A15E4[1].isbg = 0;
    D_800A15E4[0].isbg = 0;
    D_800A15E4[1].dfe = 0;
    D_800A15E4[0].dfe = 0;
    D_800A15E4[1].dtd = 0;
    D_800A15E4[0].dtd = 0;
    D_800A15E4[1].tpage = 0;
    D_800A15E4[0].tpage = 0;
    D_800A15E4[0].r0 = r;
    D_800A15E4[0].g0 = g;
    D_800A15E4[0].b0 = b;
    D_800A15E4[1].r0 = r;
    D_800A15E4[1].g0 = g;
    D_800A15E4[1].b0 = b;
    D_800A15E0 = 0;
}

static inline void ds_flip_and_pad(void) {
    u32 pad;
    u32 pad2;
    u32 old1;
    u32 old2;

    func_80043DD8(0);
    func_8003CEDC(0);
    D_800A15E0 = D_800A15E0 == 0;
    func_800444AC((M2C_UNK *)&D_800A169C[D_800A15E0]);
    func_800443B0(&D_800A15E4[D_800A15E0]);
    D_800A16C4 = &D_800A169C[D_800A15E0];
    D_800A16C8 = &D_800A15E4[D_800A15E0];
    pad = func_8001C808();
    pad2 = pad >> 16;
    old1 = D_800A16CC;
    old2 = D_800A16D0;
    D_800A16D4 = pad;
    D_800A16D8 = pad2;
    D_800A16CC = ~pad;
    D_800A16D0 = ~pad2;
    D_800A16DC = old1 & pad;
    D_800A16E0 = old2 & pad2;
}

void func_800A0C58(void) {
    Rect16 rc;
    u8 cd_res[8];
    s16 c;
    s32 i;
    u32 f;
    u8 *p;
    DsTile *tile;

    func_80043D3C(0);
    ds_init_disp(0x280, 0x1E0, 0, 0, 0);
    func_80033F40(0x1F480, 0x800, 0x800B0000, 0);
    D_8009A000 = 0x10;
    D_8009A004 = 0x800B0000;
    func_8002DA7C();
    func_80033FC4(0x1F400, 0x40000, 0x800B0000, 0);
    rc.x = 0;
    rc.y = 0;
    rc.w = 0x280;
    rc.h = 0x1E0;
    func_80043F6C(&rc, 0, 0, 0);
    ds_flip_and_pad();
    while (func_80034B44() != 0) {
    }

    func_80043D3C(1);
    c = 0xFF;
    do {
        ds_flip_and_pad();
        i = D_800A15E0;
        f = func_80044908() ^ 1;
        p = (u8 *)0x800B0000 + (f * 0x480);
        {
            gte_reg_v1(one);
            s32 y0;
            rc.w = 0x240;
            one = 1;
            gte_use(one);
            y0 = f + 0x20;
            rc.y = 0x20;
            gte_barrier();
            rc.x = 0x20;
            rc.h = one;
            rc.y = y0;
            while (rc.y < 0x1C0) {
                func_80044000(&rc, p);
                rc.y += 2;
                p += 0x900;
            }
        }

        func_80044244(&D_800A16E4[i], 1);
        tile = (DsTile *)(i * 16);
        tile = (DsTile *)((s32)tile + (s32)D_800A16EC);
        func_800469B0(tile);
        func_80046848(tile, 1);
        tile->r0 = c;
        tile->g0 = c;
        tile->b0 = c;
        tile->x0 = 0x20;
        tile->y0 = 0x20;
        tile->w = 0x240;
        tile->h = 0x1A0;
        func_80046794(&D_800A16E4[i], tile);
        func_80044A68(&D_800A170C[i], 0, 0, func_8004656C(2, 2, 0, 0) & 0xFFFF, 0);
        func_80046794(&D_800A16E4[i], &D_800A170C[i]);
        func_8004433C(&D_800A16E4[i]);
        if (D_800A16DC & 0x9F0) {
            break;
        }
        c -= 4;
    } while (c >= 0);

    if (!(D_800A16DC & 0x9F0)) {
        do {
            ds_flip_and_pad();
        } while (!(D_800A16DC & 0x9F0));
    }

    D_8009A000 = 0xC1;
    D_8009A004 = 0x3C;
    D_8009A008 = 0;
    func_8002DA7C();
    c = 0x40;
    do {
        ds_flip_and_pad();
        i = D_800A15E0;
        func_80044244(&D_800A16E4[i], 1);
        tile = (DsTile *)(i * 16);
        tile = (DsTile *)((s32)tile + (s32)D_800A16EC);
        func_800469B0(tile);
        func_80046848(tile, 1);
        tile->r0 = 8;
        tile->g0 = 8;
        tile->b0 = 8;
        tile->w = 0x280;
        tile->x0 = 0;
        tile->y0 = 0;
        tile->h = 0x1E0;
        func_80046794(&D_800A16E4[i], tile);
        func_80044A68(&D_800A170C[i], 0, 0, func_8004656C(2, 2, 0, 0) & 0xFFFF, 0);
        func_80046794(&D_800A16E4[i], &D_800A170C[i]);
        func_8004433C(&D_800A16E4[i]);
        c--;
    } while (c != 0);
}
