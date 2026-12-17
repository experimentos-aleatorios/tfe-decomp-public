/*
 * probes/r_422a80/READABLE.c -- Clean C reconstruction of 0x00422a80
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422a80..0x00422b4b (203 B code / 208 B span, TU 12/GAME)
 * - Semantics: Initializes viewport center as (width/2, height/2) via
 *   fn_458ac0 and passes arg3 to fn_458c40. For 640-wide mode uses zero
 *   offsets; otherwise uses v=256, v2=320. Configures four UI panel globals
 *   (g_00a380c0, g_00a3811c, g_00a4a058, g_00a4a0b4) via fn_454b80/fn_454b40,
 *   sets panel flag bytes (f16/f18=1, f17=0) and height words (f0e=height),
 *   then calls fn_458320(1).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (208/203/208, differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct PanelA {
    unsigned char pad0[0x16];
    unsigned char f16;
    unsigned char f17;
    unsigned char f18;
    unsigned char pad19[0x43];
} PanelA; /* 0x5c */

typedef struct PanelB {
    unsigned char pad0[0x0e];
    short f0e;
    unsigned char pad10[0x4c];
} PanelB; /* 0x5c */

extern PanelA g_00a380c0;
extern PanelB g_00a3811c;
extern PanelA g_00a4a058;
extern PanelB g_00a4a0b4;

extern void __fastcall fn_458ac0(int x, int y);
extern void __fastcall fn_458c40(int v);
extern void __fastcall fn_454b80(void *p, int a, int b, int w, int h);
extern void __fastcall fn_454b40(void *p, int a, int b, int w, int h);
extern void __fastcall fn_458320(int v);

void __fastcall t_422a80(int width, int height, int arg3)
{
    int v;
    int v2;

    fn_458ac0(width / 2, height / 2);
    fn_458c40(arg3);

    if (width == 640) {
        v = 0;
        v2 = 0;
    } else {
        v = 256;
        v2 = 320;
    }

    fn_454b80(&g_00a380c0, 0, v, width, height);
    fn_454b40(&g_00a3811c, v2, 256, width, height);
    fn_454b80(&g_00a4a058, v2, 256, width, height);
    fn_454b40(&g_00a4a0b4, 0, v, width, height);

    g_00a4a058.f17 = 0;
    g_00a380c0.f17 = 0;
    g_00a4a058.f18 = 1;
    g_00a380c0.f18 = 1;
    g_00a4a058.f16 = 1;
    g_00a380c0.f16 = 1;
    g_00a3811c.f0e = (short)height;
    g_00a4a0b4.f0e = (short)height;
    fn_458320(1);
}
