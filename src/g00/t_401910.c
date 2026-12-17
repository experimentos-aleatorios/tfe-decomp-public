/*
 * src/g00/t_401910.c -- Clean C reconstruction of PC.EXE 0x00401910
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401910..0x00401dff (TU 0, GAME; 1,259 B code / 1,264 B span).
 * - Semantics: for buffer index `n` and tile selector `mode` (0..4), initializes
 *   the corresponding PolyFT4 primitive in g_00a70960[n].poly[mode] via
 *   SetPolyFT4 (fn_457100), GetTPage(0, 1, 0x280, 0) (fn_457590), neutral RGB
 *   0x80, CLUT 0x4028 + mode*0x40, UV/XY quad coordinates, and submits it to
 *   ordering table g_00a70774[n] via AddPrim (fn_454d20).
 * - Callees: fn_457100, fn_457590, fn_454d20.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 1264/1264 B span, 0 differing bytes, 130 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */
typedef unsigned char u8;
typedef unsigned short u16;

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
} PolyFT4;

typedef struct UI5 {
    PolyFT4 poly[5];
} UI5;

typedef struct PriList {
    u8 pad[0x100];
} PriList;

extern UI5 g_00a70960[];
extern PriList g_00a70774[];

extern void __fastcall fn_457100(PolyFT4 *p);
extern u16 __fastcall fn_457590(int tp, int abr, int x, int y);
extern void __fastcall fn_454d20(void *list, PolyFT4 *p);

void __fastcall t_401910(u8 n, u8 mode)
{
    if (mode == 0) {
        fn_457100(&g_00a70960[n].poly[0]);
        g_00a70960[n].poly[0].r0 = 0x80;
        g_00a70960[n].poly[0].g0 = 0x80;
        g_00a70960[n].poly[0].b0 = 0x80;
        g_00a70960[n].poly[0].tpage = fn_457590(0, 1, 0x280, 0);
        g_00a70960[n].poly[0].clut = 0x4028;
        g_00a70960[n].poly[0].u0 = 0x00;
        g_00a70960[n].poly[0].v0 = 0x00;
        g_00a70960[n].poly[0].u1 = 0x7f;
        g_00a70960[n].poly[0].v1 = 0x00;
        g_00a70960[n].poly[0].u2 = 0x00;
        g_00a70960[n].poly[0].v2 = 0x3f;
        g_00a70960[n].poly[0].u3 = 0x7f;
        g_00a70960[n].poly[0].v3 = 0x3f;
        g_00a70960[n].poly[0].x0 = 0x001f;
        g_00a70960[n].poly[0].y0 = 0x0019;
        g_00a70960[n].poly[0].x1 = 0x009e;
        g_00a70960[n].poly[0].y1 = 0x0019;
        g_00a70960[n].poly[0].x2 = 0x001f;
        g_00a70960[n].poly[0].y2 = 0x0058;
        g_00a70960[n].poly[0].x3 = 0x009e;
        g_00a70960[n].poly[0].y3 = 0x0058;
        fn_454d20(&g_00a70774[n], &g_00a70960[n].poly[0]);
    }
    if (mode == 1) {
        fn_457100(&g_00a70960[n].poly[1]);
        g_00a70960[n].poly[1].r0 = 0x80;
        g_00a70960[n].poly[1].g0 = 0x80;
        g_00a70960[n].poly[1].b0 = 0x80;
        g_00a70960[n].poly[1].tpage = fn_457590(0, 1, 0x280, 0);
        g_00a70960[n].poly[1].clut = 0x4068;
        g_00a70960[n].poly[1].u0 = 0x80;
        g_00a70960[n].poly[1].v0 = 0x00;
        g_00a70960[n].poly[1].u1 = 0xff;
        g_00a70960[n].poly[1].v1 = 0x00;
        g_00a70960[n].poly[1].u2 = 0x80;
        g_00a70960[n].poly[1].v2 = 0x3f;
        g_00a70960[n].poly[1].u3 = 0xff;
        g_00a70960[n].poly[1].v3 = 0x3f;
        g_00a70960[n].poly[1].x0 = 0x0060;
        g_00a70960[n].poly[1].y0 = 0x0060;
        g_00a70960[n].poly[1].x1 = 0x00df;
        g_00a70960[n].poly[1].y1 = 0x0060;
        g_00a70960[n].poly[1].x2 = 0x0060;
        g_00a70960[n].poly[1].y2 = 0x009f;
        g_00a70960[n].poly[1].x3 = 0x00df;
        g_00a70960[n].poly[1].y3 = 0x009f;
        fn_454d20(&g_00a70774[n], &g_00a70960[n].poly[1]);
    }
    if (mode == 2) {
        fn_457100(&g_00a70960[n].poly[2]);
        g_00a70960[n].poly[2].r0 = 0x80;
        g_00a70960[n].poly[2].g0 = 0x80;
        g_00a70960[n].poly[2].b0 = 0x80;
        g_00a70960[n].poly[2].tpage = fn_457590(0, 1, 0x280, 0);
        g_00a70960[n].poly[2].clut = 0x40a8;
        g_00a70960[n].poly[2].u0 = 0x00;
        g_00a70960[n].poly[2].v0 = 0x40;
        g_00a70960[n].poly[2].u1 = 0x7f;
        g_00a70960[n].poly[2].v1 = 0x40;
        g_00a70960[n].poly[2].u2 = 0x00;
        g_00a70960[n].poly[2].v2 = 0x7f;
        g_00a70960[n].poly[2].u3 = 0x7f;
        g_00a70960[n].poly[2].v3 = 0x7f;
        g_00a70960[n].poly[2].x0 = 0x00a1;
        g_00a70960[n].poly[2].y0 = 0x0019;
        g_00a70960[n].poly[2].x1 = 0x0120;
        g_00a70960[n].poly[2].y1 = 0x0019;
        g_00a70960[n].poly[2].x2 = 0x00a1;
        g_00a70960[n].poly[2].y2 = 0x0058;
        g_00a70960[n].poly[2].x3 = 0x0120;
        g_00a70960[n].poly[2].y3 = 0x0058;
        fn_454d20(&g_00a70774[n], &g_00a70960[n].poly[2]);
    }
    if (mode == 3) {
        fn_457100(&g_00a70960[n].poly[3]);
        g_00a70960[n].poly[3].r0 = 0x80;
        g_00a70960[n].poly[3].g0 = 0x80;
        g_00a70960[n].poly[3].b0 = 0x80;
        g_00a70960[n].poly[3].tpage = fn_457590(0, 1, 0x280, 0);
        g_00a70960[n].poly[3].clut = 0x40e8;
        g_00a70960[n].poly[3].u0 = 0x80;
        g_00a70960[n].poly[3].v0 = 0x40;
        g_00a70960[n].poly[3].u1 = 0xff;
        g_00a70960[n].poly[3].v1 = 0x40;
        g_00a70960[n].poly[3].u2 = 0x80;
        g_00a70960[n].poly[3].v2 = 0x7f;
        g_00a70960[n].poly[3].u3 = 0xff;
        g_00a70960[n].poly[3].v3 = 0x7f;
        g_00a70960[n].poly[3].x0 = 0x00a1;
        g_00a70960[n].poly[3].y0 = 0x00a7;
        g_00a70960[n].poly[3].x1 = 0x0120;
        g_00a70960[n].poly[3].y1 = 0x00a7;
        g_00a70960[n].poly[3].x2 = 0x00a1;
        g_00a70960[n].poly[3].y2 = 0x00e6;
        g_00a70960[n].poly[3].x3 = 0x0120;
        g_00a70960[n].poly[3].y3 = 0x00e6;
        fn_454d20(&g_00a70774[n], &g_00a70960[n].poly[3]);
    }
    if (mode == 4) {
        fn_457100(&g_00a70960[n].poly[4]);
        g_00a70960[n].poly[4].r0 = 0x80;
        g_00a70960[n].poly[4].g0 = 0x80;
        g_00a70960[n].poly[4].b0 = 0x80;
        g_00a70960[n].poly[4].tpage = fn_457590(0, 1, 0x280, 0);
        g_00a70960[n].poly[4].clut = 0x4128;
        g_00a70960[n].poly[4].u0 = 0x00;
        g_00a70960[n].poly[4].v0 = 0x80;
        g_00a70960[n].poly[4].u1 = 0x7f;
        g_00a70960[n].poly[4].v1 = 0x80;
        g_00a70960[n].poly[4].u2 = 0x00;
        g_00a70960[n].poly[4].v2 = 0xbf;
        g_00a70960[n].poly[4].u3 = 0x7f;
        g_00a70960[n].poly[4].v3 = 0xbf;
        g_00a70960[n].poly[4].x0 = 0x001f;
        g_00a70960[n].poly[4].y0 = 0x00a7;
        g_00a70960[n].poly[4].x1 = 0x009e;
        g_00a70960[n].poly[4].y1 = 0x00a7;
        g_00a70960[n].poly[4].x2 = 0x001f;
        g_00a70960[n].poly[4].y2 = 0x00e6;
        g_00a70960[n].poly[4].x3 = 0x009e;
        g_00a70960[n].poly[4].y3 = 0x00e6;
        fn_454d20(&g_00a70774[n], &g_00a70960[n].poly[4]);
    }
}
