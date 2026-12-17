#include <stdlib.h>
#include <string.h>
/*
 * src/g25/t_44d2b0.c -- Clean C reconstruction of 0x0044d2b0 (320 B code / 320 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d2b0..0x0044d3f0 (TU 25, GAME).
 * - Semantics: Actor cell-transition step — when bit 0x200000 of flags_250 is set,
 *   current cell flags bit 0x20000000 is clear, player cell != next cell, and
 *   byte_2F7 != 0, advances idx_2BC to idx_2BE, updates vel_x/vel_z from target
 *   Cell sx/sz, resets state bytes and flags, clears bits 0x1F00 across all 0x30
 *   signed short slot entries (`self->slot[i] &= ~0x1F00` narrows directly to
 *   `and BYTE PTR [eax+1], 0xe0`), and invokes fn_424b60(self, 0x27, 0, 1).
 *   Otherwise sets bit 0x10000000 in flags_248.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short i16;
typedef int i32;

typedef struct Actor {
    u8    pad_000[0xF0];
    short slot[0x30];        /* 0xF0 */
    u8    pad_150[0xB0];     /* 0x150 */
    i32   vel_x;             /* 0x200 */
    i32   pad_204;           /* 0x204 */
    i32   vel_z;             /* 0x208 */
    u8    pad_20C[0x3C];     /* 0x20C */
    u32   flags_248;         /* 0x248 */
    u32   flags_24C;         /* 0x24C */
    u32   flags_250;         /* 0x250 */
    u8    pad_254[0x68];     /* 0x254 */
    i16   idx_2BC;           /* 0x2BC */
    i16   idx_2BE;           /* 0x2BE */
    i16   pad_2C0;           /* 0x2C0 */
    i16   word_2C2;          /* 0x2C2 */
    u8    pad_2C4[0x2E];     /* 0x2C4 */
    u8    byte_2F2;          /* 0x2F2 */
    u8    pad_2F3[4];        /* 0x2F3 */
    u8    byte_2F7;          /* 0x2F7 */
    u8    pad_2F8[0xA];      /* 0x2F8 */
    u8    byte_302;          /* 0x302 */
    u8    pad_303[2];        /* 0x303 */
    u8    byte_305;          /* 0x305 */
    u8    byte_306;          /* 0x306 */
    u8    pad_307;           /* 0x307 */
    u8    byte_308;          /* 0x308 */
    u8    byte_309;          /* 0x309 */
    u8    byte_30A;          /* 0x30A */
} Actor;

typedef struct Cell {
    u8  pad_00[4];
    u32 flags;              /* 0x04 */
    u8  pad_08[2];
    i16 sx;                 /* 0x0A */
    i16 sz;                 /* 0x0C */
    u8  pad_0E[0x16];
} Cell;

typedef struct Table16 {
    u16 value;
    u8  pad_02[0x0E];
} Table16;

extern Cell *g_00a2fa00;
extern Actor *g_004c6560;
extern Table16 g_00a362d4[];

extern void __fastcall fn_424b60(Actor *self, int mode, int arg0, int arg1);

void __fastcall t_44d2b0(Actor *self)
{
    i16 next;
    int i;

    if ((self->flags_250 & 0x200000)
        && !(g_00a2fa00[self->idx_2BC].flags & 0x20000000)
        && g_004c6560->idx_2BC != self->idx_2BE
        && self->byte_2F7 != 0) {
        next = self->idx_2BE;

        self->flags_24C |= 0x10;
        self->byte_2F7--;
        self->word_2C2 = g_00a362d4[self->byte_2F2].value;
        self->idx_2BC = next;

        self->vel_x = (-g_00a2fa00[next].sx) << 8;
        self->vel_z = g_00a2fa00[next].sz << 8;

        self->byte_308 = 0;
        self->byte_309 = 0;
        self->byte_306 = 0x7F;
        self->byte_305 = 0;
        self->byte_30A = 0;
        self->byte_302 = 0;

        self->flags_248 &= 0xE907FFFF;
        self->flags_24C &= 0xBFFBFFFF;

        for (i = 0; i < 0x30; i++) {
            self->slot[i] &= ~0x1F00;
        }

        fn_424b60(self, 0x27, 0, 1);
    } else {
        self->flags_248 |= 0x10000000;
    }
}
