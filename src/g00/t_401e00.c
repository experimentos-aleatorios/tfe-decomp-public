/*
 * src/g00/t_401e00.c -- reconstruction of 0x00401e00 (426 B code / 432 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401e00 (TU 0, GAME).
 * - Semantics: for buffer index `n`, fills two POLY_FT4 primitives (a 256x256
 *   quad and a 65x256 quad covering 320x256) at g_00a70b00[n].poly[0..1],
 *   then queues each one into the per-buffer ordering table g_00a70768[n].
 * - Callees: fn_457100 = SetPolyFT4, fn_457590(tp, abr, x, y) = GetTPage,
 *   fn_454d20 = AddPrim.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct PolyFT4 {
    unsigned int tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    short x0;
    short y0;
    u8 u0;
    u8 v0;
    u16 clut;
    short x1;
    short y1;
    u8 u1;
    u8 v1;
    u16 tpage;
    short x2;
    short y2;
    u8 u2;
    u8 v2;
    u16 pad1e;
    short x3;
    short y3;
    u8 u3;
    u8 v3;
    u16 pad26;
} PolyFT4; /* sizeof == 0x28 */

typedef struct UIPair {
    PolyFT4 poly[2];
} UIPair; /* sizeof == 0x50 */

typedef struct PriList {
    u8 pad[0x100];
} PriList; /* sizeof == 0x100 */

extern UIPair g_00a70b00[];
extern PriList g_00a70768[];

extern void __fastcall fn_457100(PolyFT4 *p);
extern u16 __fastcall fn_457590(int tp, int abr, int x, int y);
extern void __fastcall fn_454d20(void *list, PolyFT4 *p);

void __fastcall t_401e00(u8 n)
{
    fn_457100(&g_00a70b00[n].poly[0]);
    g_00a70b00[n].poly[0].r0 = 0x80;
    g_00a70b00[n].poly[0].g0 = 0x80;
    g_00a70b00[n].poly[0].b0 = 0x80;
    g_00a70b00[n].poly[0].tpage = fn_457590(0, 1, 0x300, 0);
    g_00a70b00[n].poly[0].clut = 0x4030;
    g_00a70b00[n].poly[0].u0 = 0x00;
    g_00a70b00[n].poly[0].v0 = 0x00;
    g_00a70b00[n].poly[0].u1 = 0xff;
    g_00a70b00[n].poly[0].v1 = 0x00;
    g_00a70b00[n].poly[0].u2 = 0x00;
    g_00a70b00[n].poly[0].v2 = 0xff;
    g_00a70b00[n].poly[0].u3 = 0xff;
    g_00a70b00[n].poly[0].v3 = 0xff;
    g_00a70b00[n].poly[0].x0 = 0x0000;
    g_00a70b00[n].poly[0].y0 = 0x0000;
    g_00a70b00[n].poly[0].x1 = 0x00ff;
    g_00a70b00[n].poly[0].y1 = 0x0000;
    g_00a70b00[n].poly[0].x2 = 0x0000;
    g_00a70b00[n].poly[0].y2 = 0x00ff;
    g_00a70b00[n].poly[0].x3 = 0x00ff;
    g_00a70b00[n].poly[0].y3 = 0x00ff;
    fn_454d20(&g_00a70768[n], &g_00a70b00[n].poly[0]);

    fn_457100(&g_00a70b00[n].poly[1]);
    g_00a70b00[n].poly[1].r0 = 0x80;
    g_00a70b00[n].poly[1].g0 = 0x80;
    g_00a70b00[n].poly[1].b0 = 0x80;
    g_00a70b00[n].poly[1].tpage = fn_457590(0, 1, 0x340, 0);
    g_00a70b00[n].poly[1].clut = 0x4030;
    g_00a70b00[n].poly[1].u0 = 0x00;
    g_00a70b00[n].poly[1].v0 = 0x00;
    g_00a70b00[n].poly[1].u1 = 0x40;
    g_00a70b00[n].poly[1].v1 = 0x00;
    g_00a70b00[n].poly[1].u2 = 0x00;
    g_00a70b00[n].poly[1].v2 = 0xff;
    g_00a70b00[n].poly[1].u3 = 0x40;
    g_00a70b00[n].poly[1].v3 = 0xff;
    g_00a70b00[n].poly[1].x0 = 0x00ff;
    g_00a70b00[n].poly[1].y0 = 0x0000;
    g_00a70b00[n].poly[1].x1 = 0x0140;
    g_00a70b00[n].poly[1].y1 = 0x0000;
    g_00a70b00[n].poly[1].x2 = 0x00ff;
    g_00a70b00[n].poly[1].y2 = 0x00ff;
    g_00a70b00[n].poly[1].x3 = 0x0140;
    g_00a70b00[n].poly[1].y3 = 0x00ff;
    fn_454d20(&g_00a70768[n], &g_00a70b00[n].poly[1]);
}
