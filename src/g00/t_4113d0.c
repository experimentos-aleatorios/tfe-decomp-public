/*
 * probes/r_4113d0/READABLE.c
 *
 * MATCHED: 0x004113d0..0x00411600 (545 B code / 560 B span, TU g00)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 38/38 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Merged 0xCC mid-instruction false-split (`0x004113d0..0x00411480` + `0x00411480..0x00411600`,
 *   where `mov edx, ds:0xa2d7cc` had `0xcc` as its low address byte).
 * - Sections: `.text` only (no `.rdata`/`.data`/`.bss`).
 * - Key breakthroughs:
 *   1. Writing `angle = (unsigned short)(g_004c6538 * 32)` and `* 64` (instead of `<< 5` / `<< 6`)
 *      and reading `g_004c6538`/`g_004c63d4` directly locked `+0x00..+0xf0` and `+0x120..+0x220`.
 *   2. Including standard C89 headers `<stdio.h>` and `<stdlib.h>` restored MSVC 5.0 symbol-table
 *      tie-breaking on the two commutative 16-bit additions at `+0xf1` (`x1`) and `+0x111` (`x3`)
 *      (`mov edi, ds:0xa2d7cc; mov dx, cx/ax; add dx, WORD PTR [esi]`), dropping `d=12 -> 0`.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Pos3 {
    short x;
    short y;
    short z;
} Pos3;

typedef struct Obj4113d0 {
    unsigned char pad_00[0x244];
    unsigned int *ot_244;
} Obj4113d0;

typedef struct POLY_FT4 {
    unsigned int tag;       /* +0x00 */
    unsigned char r0;       /* +0x04 */
    unsigned char g0;       /* +0x05 */
    unsigned char b0;       /* +0x06 */
    unsigned char code;     /* +0x07 */
    short x0;               /* +0x08 */
    short y0;               /* +0x0a */
    unsigned char u0;       /* +0x0c */
    unsigned char v0;       /* +0x0d */
    unsigned short clut;    /* +0x0e */
    short x1;               /* +0x10 */
    short y1;               /* +0x12 */
    unsigned char u1;       /* +0x14 */
    unsigned char v1;       /* +0x15 */
    unsigned short tpage;   /* +0x16 */
    short x2;               /* +0x18 */
    short y2;               /* +0x1a */
    unsigned char u2;       /* +0x1c */
    unsigned char v2;       /* +0x1d */
    unsigned short pad1e;   /* +0x1e */
    short x3;               /* +0x20 */
    short y3;               /* +0x22 */
    unsigned char u3;       /* +0x24 */
    unsigned char v3;       /* +0x25 */
    unsigned short pad26;   /* +0x26 */
} POLY_FT4;

extern Obj4113d0 *g_004c63d0;
extern int g_004c63d4;
extern int g_004c6538;

extern POLY_FT4 *g_00a2d7cc;
extern int g_00a2d7e4;
extern int g_00a365dc;
extern unsigned short g_00a365ee;

extern short __fastcall fn_40cff0(int angle);
extern short __fastcall fn_40d010(int angle);
extern void __fastcall fn_454d20(unsigned int *ot, POLY_FT4 *poly);

void __fastcall t_4113d0(Obj4113d0 *obj, Pos3 *pos, int scale)
{
    int angle;
    int radius;
    int s, c;
    int dx, dy;
    int otz;

    angle = (unsigned short)(g_004c6538 * 32);
    if (g_004c63d0 != obj) {
        g_004c63d0 = obj;
        g_004c63d4 = g_004c6538;
    }

    if (g_004c6538 - g_004c63d4 < 0x100) {
        radius = ((0x200 - (g_004c6538 - g_004c63d4)) * scale) / 256;
        angle = (unsigned short)(g_004c6538 * 64);
    } else {
        radius = scale;
    }

    s = fn_40cff0(angle);
    c = fn_40d010(angle);
    dx = ((s - c) * radius) >> 14;
    dy = ((c + s) * radius) >> 14;

    if (g_00a2d7e4 != 0x310) {
        g_00a2d7cc->code = 0x2c;
        g_00a2d7cc->code &= 0xfe;
        g_00a2d7cc->code &= 0xfd;
        *(unsigned int *)&g_00a2d7cc->r0 = 0x2c808080;

        g_00a2d7cc->x0 = (short)(pos->x - dx);
        g_00a2d7cc->x1 = (short)(dy + pos->x);
        g_00a2d7cc->x2 = (short)(pos->x - dy);
        g_00a2d7cc->x3 = (short)(dx + pos->x);

        g_00a2d7cc->y0 = (short)(pos->y - dy);
        g_00a2d7cc->y1 = (short)(pos->y - dx);
        g_00a2d7cc->y2 = (short)(dx + pos->y);
        g_00a2d7cc->y3 = (short)(dy + pos->y);

        g_00a2d7cc->u0 = 0x40;
        g_00a2d7cc->u2 = 0x40;
        g_00a2d7cc->u3 = 0x5f;
        g_00a2d7cc->u1 = 0x5f;
        g_00a2d7cc->v1 = 0x60;
        g_00a2d7cc->v0 = 0x60;
        g_00a2d7cc->v3 = 0x7f;
        g_00a2d7cc->v2 = 0x7f;

        g_00a2d7cc->tpage = (unsigned short)(g_00a365dc + 0x5f);
        g_00a2d7cc->clut = g_00a365ee;

        otz = pos->z - 100;
        if (otz < 0) {
            otz = 0;
        }
        if (otz > 0x7ff) {
            otz = 0x7ff;
        }
        fn_454d20(&obj->ot_244[otz], g_00a2d7cc);
        g_00a2d7cc++;
        g_00a2d7e4++;
    }
}
