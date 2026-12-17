/*
 * probes/r_4011a0/READABLE.c -- Clean C reconstruction of 0x004011a0 (196 B code / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004011a0..0x00401270 (TU 0, GAME region).
 * - Semantics: Initializes two 16-bit Rect16 records on the stack (r1 = {0, 0, 0x140, 0x100},
 *   r2 = {0, 0, ...}), selects r2's width via fn_457590 and height/mode tag from g_00a73300
 *   (0 -> 0x200/0x4020, 1 -> 0x280/0x4060, 2 -> 0x300/0x40a0), and submits both along with
 *   the current double-buffered draw lists g_00a70b00[g_004c6330] and g_00a702a0[g_004c6330]
 *   to fn_401050.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 208/208 B span, 0 differing bytes, relocs=10, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Rect16 {
    short x;
    short y;
    short w;
    short h;
} Rect16;

typedef struct PolyFT4 {
    unsigned char pad0[40];
} PolyFT4;

typedef struct DrawBufPolys {
    PolyFT4 poly[128];
} DrawBufPolys; /* sizeof == 0x1400 */

typedef struct DrawBufOT {
    unsigned char data[0x100];
} DrawBufOT; /* sizeof == 0x100 */

extern int g_00a73300;
extern int g_004c6330;
extern DrawBufOT g_00a702a0[];
extern DrawBufPolys g_00a70b00[];

extern short __fastcall fn_457590(int a, int b, int c, int d);
extern void __fastcall fn_401050(DrawBufPolys *polys, DrawBufOT *ot, Rect16 *r1, Rect16 *r2);

void __fastcall t_4011a0(void)
{
    Rect16 r2;
    Rect16 r1;

    r1.w = 0x140;
    r1.x = 0;
    r1.y = 0;
    r1.h = 0x100;
    r2.x = 0;
    r2.y = 0;

    if (g_00a73300 == 0) {
        short w = fn_457590(0, 0, 0x200, 0);
        r2.h = 0x4020;
        r2.w = w;
    }
    if (g_00a73300 == 1) {
        short w = fn_457590(0, 0, 0x280, 0);
        r2.h = 0x4060;
        r2.w = w;
    }
    if (g_00a73300 == 2) {
        short w = fn_457590(0, 0, 0x300, 0);
        r2.h = 0x40a0;
        r2.w = w;
    }

    fn_401050(&g_00a70b00[g_004c6330], &g_00a702a0[g_004c6330], &r1, &r2);
}
