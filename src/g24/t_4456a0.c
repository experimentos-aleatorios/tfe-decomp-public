#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004456a0 (TU 24), 676 bytes of code.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int i32;
typedef short i16;

typedef struct FlagEntry {
    u32 flags;
    u16 id;
    u16 pad_6;
    u16 field_8;
    u16 field_a;
    u16 pad_c;
    u16 field_e;
} FlagEntry;

typedef struct Unit {
    u8 pad0[0x218];
    u16 field_218;
    u8 pad21a[0x2];
    u16 field_21c;
    u8 pad21e[0x2a];
    u32 field_248;
    u8 pad24c[0x8];
    u32 field_254;
    u8 pad258[0x3c];
    u32 field_294;
    u8 pad298[0x1e];
    u16 field_2b6;
    u16 field_2b8;
    u8 pad2ba[0x4];
    u16 field_2be;
    u8 pad2c0[0x2c];
    u8 field_2ec;
    u8 pad2ed[0x4];
    u8 field_2f1;
} Unit;

typedef struct ActionRow {
    u8 pad0[0x62];
    u16 adjust_x;
    u8 pad64[0x2];
    u8 adjust_y_hi;
    u8 pad67[0x11];
    u16 id;
    u16 flags;
} ActionRow;

extern ActionRow g_00a2fbdc[32];
extern u16 g_00a366d0;
extern u16 g_00a366d2;
extern void *g_00a362a8[];
extern ActionRow *g_00a69280;

extern int __fastcall fn_40f950(Unit *u, int flags, i32 value);
extern void __fastcall fn_410b30(Unit *u);
extern void __fastcall fn_410c20(Unit *u);
extern void __fastcall fn_40c9e0(Unit *u);
extern void __fastcall fn_40ca00(Unit *u);
extern void __fastcall fn_441290(Unit *u, i32 value);

void __fastcall t_4456a0(Unit *u, int unused_edx, int unused_stack, FlagEntry *fe)
{
    int i;
    ActionRow *row;

    row = g_00a2fbdc;
    i = 0;
    for (; i < 32; i++, row++) {
        i16 a = (i16)row->flags;
        if ((a & 1) == 0)
            continue;
        if ((a & 0x400) != 0)
            continue;
        if ((u->field_2f1 == 0 && row->id == fe->id) ||
            (u->field_2f1 && row->id == u->field_2be))
            break;
    }

    if (i < 32 && u->field_2f1 != 0) {
        u->field_218 = (u16)(u->field_218 + (u16)(row->adjust_x << 8));
        u->field_21c = (u16)(u->field_21c - (u16)((u16)row->adjust_y_hi << 8));
        return;
    }

    if (fn_40f950(u, (i32)(fe->flags & 0x4000), (i32)(i16)fe->field_8) != 0 &&
        (fe->flags & 0x40000000u) != 0) {
        g_00a366d0 = 0;
        g_00a366d2 = 0;
        if ((fe->flags & 0x4000u) != 0)
            u->field_2b6 = fe->field_8;
        else
            u->field_2b6 = 0;
        u->field_2b8 = 0;
        u->field_294 &= ~0x1800u;
        u->field_248 &= ~0x20u;
        fn_410b30(u);
        if ((fe->flags & 0x80000000u) != 0)
            fn_40c9e0(u);
        else
            fn_40ca00(u);
    }

    if (fn_40f950(u, (i32)(fe->flags & 0x1000), (i32)(i16)fe->field_a) != 0) {
        if ((fe->flags & 0x08000000u) != 0) {
        g_00a366d0 = 0;
        g_00a366d2 = 0;
        if ((fe->flags & 0x1000u) != 0)
            u->field_2b6 = fe->field_a;
        else
            u->field_2b6 = 0;
        u->field_2b8 = 0;
        u->field_294 &= ~0x1800u;
        u->field_248 &= ~0x20u;
        fn_410b30(u);
        if ((fe->flags & 0x10000000u) != 0)
            fn_40c9e0(u);
        else
            fn_40ca00(u);
        }
        if (i < 32)
            g_00a69280 = row;
    } else if (u->field_2f1 == 0 && u->field_2ec == 0 &&
               (u->field_294 & 0x1800u) == 0 &&
               (u->field_248 & 0x20u) == 0 &&
               (fe->flags & 0x1000u) != 0 &&
               u->field_2b6 == fe->field_a &&
               i < 32) {
        g_00a69280 = row;
    }

    if (i < 32 && u->field_2ec != 0 && (fe->flags & 0x1000u) != 0 &&
        (i32)(i16)u->field_2b8 + (i32)(i16)u->field_2b6 <= (i32)(i16)fe->field_a) {
        fn_410c20(u);
        u->field_248 = (u->field_248 & ~0x20000u) | 0x10000u;
        fn_441290(u, (i32)(i16)fe->id);
        u->field_2b6 = fe->field_a;
        u->field_254 = (u32)g_00a362a8[fe->field_e];
        u->field_294 &= ~0x1800u;
        u->field_2b8 = 0;
        u->field_248 &= ~0x20u;
        fn_410b30(u);
    }
}
