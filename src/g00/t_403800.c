/*
 * probes/r_403800/READABLE.c -- Clean C reconstruction of 0x00403800 (650 B code / 656 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00403800..0x00403a90 (TU 0, GAME).
 * - Semantics: Sets up the 4 corner PolyFT4 primitives of the active double-buffered
 *   overlay quad g_00a6afe0[g_004c6330].e[0..3] (screen corners with horizontally/vertically
 *   mirrored UVs in 0x60..0x7f x 0xc0..0xdf), updates RGB tint from g_004b5c58->f15 + 0x80,
 *   assigns tpage = fn_457590(0, 1, 0x380, 0), clut = 0x40e0, calls fn_457660(..., 1), and
 *   submits each quad to ordering table g_00a702c8[g_004c6330] via fn_454d20.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 656/656 B span, 650 B code, 0 differing bytes, 79 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct PolyFT4 {
    unsigned int tag;   /* +0x00 */
    u8 r0;              /* +0x04 */
    u8 g0;              /* +0x05 */
    u8 b0;              /* +0x06 */
    u8 code;            /* +0x07 */
    short x0;           /* +0x08 */
    short y0;           /* +0x0a */
    u8 u0;              /* +0x0c */
    u8 v0;              /* +0x0d */
    u16 clut;           /* +0x0e */
    short x1;           /* +0x10 */
    short y1;           /* +0x12 */
    u8 u1;              /* +0x14 */
    u8 v1;              /* +0x15 */
    u16 tpage;          /* +0x16 */
    short x2;           /* +0x18 */
    short y2;           /* +0x1a */
    u8 u2;              /* +0x1c */
    u8 v2;              /* +0x1d */
    u16 pad1e;          /* +0x1e */
    short x3;           /* +0x20 */
    short y3;           /* +0x22 */
    u8 u3;              /* +0x24 */
    u8 v3;              /* +0x25 */
    u16 pad26;          /* +0x26 */
} PolyFT4; /* sizeof == 0x28 */

typedef struct Block4 {
    PolyFT4 e[4];
} Block4;

typedef struct OT256 {
    u8 data[256];
} OT256;

typedef struct State4B5C58 {
    u8 pad0[0x15];
    u8 f15;
} State4B5C58;

extern State4B5C58 *g_004b5c58;
extern int g_004c6330;
extern Block4 g_00a6afe0[2];
extern OT256 g_00a702c8[2];

extern u16 __fastcall fn_457590(int tp, int abr, int x, int y);
extern void __fastcall fn_457660(PolyFT4 *p, int abe);
extern void __fastcall fn_454d20(void *ot, PolyFT4 *p);

void __fastcall t_403800(void)
{
    int idx = g_004c6330;
    int i;

    g_00a6afe0[idx].e[0].x0 = 0;
    g_00a6afe0[idx].e[0].y0 = 0;
    g_00a6afe0[idx].e[0].x1 = 0x40;
    g_00a6afe0[idx].e[0].y1 = 0;
    g_00a6afe0[idx].e[0].x2 = 0;
    g_00a6afe0[idx].e[0].y2 = 0x20;
    g_00a6afe0[idx].e[0].x3 = 0x40;
    g_00a6afe0[idx].e[0].y3 = 0x20;
    g_00a6afe0[idx].e[0].u0 = 0x60;
    g_00a6afe0[idx].e[0].v0 = 0xc0;
    g_00a6afe0[idx].e[0].u1 = 0x7f;
    g_00a6afe0[idx].e[0].v1 = 0xc0;
    g_00a6afe0[idx].e[0].u2 = 0x60;
    g_00a6afe0[idx].e[0].v2 = 0xdf;
    g_00a6afe0[idx].e[0].u3 = 0x7f;
    g_00a6afe0[idx].e[0].v3 = 0xdf;

    g_00a6afe0[idx].e[1].x0 = 0x100;
    g_00a6afe0[idx].e[1].y0 = 0;
    g_00a6afe0[idx].e[1].x1 = 0x140;
    g_00a6afe0[idx].e[1].y1 = 0;
    g_00a6afe0[idx].e[1].x2 = 0x100;
    g_00a6afe0[idx].e[1].y2 = 0x20;
    g_00a6afe0[idx].e[1].x3 = 0x140;
    g_00a6afe0[idx].e[1].y3 = 0x20;
    g_00a6afe0[idx].e[1].u0 = 0x7f;
    g_00a6afe0[idx].e[1].v0 = 0xc0;
    g_00a6afe0[idx].e[1].u1 = 0x60;
    g_00a6afe0[idx].e[1].v1 = 0xc0;
    g_00a6afe0[idx].e[1].u2 = 0x7f;
    g_00a6afe0[idx].e[1].v2 = 0xdf;
    g_00a6afe0[idx].e[1].u3 = 0x60;
    g_00a6afe0[idx].e[1].v3 = 0xdf;

    g_00a6afe0[idx].e[2].x0 = 0;
    g_00a6afe0[idx].e[2].y0 = 0xd0;
    g_00a6afe0[idx].e[2].x1 = 0x40;
    g_00a6afe0[idx].e[2].y1 = 0xd0;
    g_00a6afe0[idx].e[2].x2 = 0;
    g_00a6afe0[idx].e[2].y2 = 0xf0;
    g_00a6afe0[idx].e[2].x3 = 0x40;
    g_00a6afe0[idx].e[2].y3 = 0xf0;
    g_00a6afe0[idx].e[2].u0 = 0x60;
    g_00a6afe0[idx].e[2].v0 = 0xdf;
    g_00a6afe0[idx].e[2].u1 = 0x7f;
    g_00a6afe0[idx].e[2].v1 = 0xdf;
    g_00a6afe0[idx].e[2].u2 = 0x60;
    g_00a6afe0[idx].e[2].v2 = 0xc0;
    g_00a6afe0[idx].e[2].u3 = 0x7f;
    g_00a6afe0[idx].e[2].v3 = 0xc0;

    g_00a6afe0[idx].e[3].x0 = 0x100;
    g_00a6afe0[idx].e[3].y0 = 0xd0;
    g_00a6afe0[idx].e[3].x1 = 0x140;
    g_00a6afe0[idx].e[3].y1 = 0xd0;
    g_00a6afe0[idx].e[3].x2 = 0x100;
    g_00a6afe0[idx].e[3].y2 = 0xf0;
    g_00a6afe0[idx].e[3].x3 = 0x140;
    g_00a6afe0[idx].e[3].y3 = 0xf0;
    g_00a6afe0[idx].e[3].u0 = 0x7f;
    g_00a6afe0[idx].e[3].v0 = 0xdf;
    g_00a6afe0[idx].e[3].u1 = 0x60;
    g_00a6afe0[idx].e[3].v1 = 0xdf;
    g_00a6afe0[idx].e[3].u2 = 0x7f;
    g_00a6afe0[idx].e[3].v2 = 0xc0;
    g_00a6afe0[idx].e[3].u3 = 0x60;
    g_00a6afe0[idx].e[3].v3 = 0xc0;

    for (i = 0; i < 4; i++) {
        g_00a6afe0[g_004c6330].e[i].r0 =
            g_00a6afe0[g_004c6330].e[i].g0 =
            g_00a6afe0[g_004c6330].e[i].b0 = (u8)(g_004b5c58->f15 + 0x80);
        g_00a6afe0[g_004c6330].e[i].tpage = fn_457590(0, 1, 0x380, 0);
        g_00a6afe0[g_004c6330].e[i].clut = 0x40e0;
        fn_457660(&g_00a6afe0[g_004c6330].e[i], 1);
        fn_454d20(&g_00a702c8[g_004c6330], &g_00a6afe0[g_004c6330].e[i]);
    }
}
