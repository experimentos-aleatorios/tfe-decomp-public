/*
 * probes/r_470850/READABLE.c -- Clean C reconstruction of 0x00470850 (214 B code / 224 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470850..0x00470923 (TU 30, GAME). __fastcall(width, height, mode).
 * - Semantics: display-mode init. Records width/height (plus width-1/height-1 copies)
 *   into the screen-dimension globals, then initializes the singleton display object
 *   (g_00a86160) via fn_45c950, choosing flag 0x101 vs 1 depending on the video
 *   flag g_00546ac8, and sets g_00510584 accordingly (1 when g_00546ac8 != 0).
 *   fn_45d6d0 then creates the primary surface (saved at g_007a09bc and passed to
 *   fn_462dd0); fn_4817d0/fn_4818b0 results are stored; three byte flags at
 *   0x7a0884..86 are cleared; returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT: PASS (differing=0, 224/224 B), lawcheck CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_004b5c68; /* width         */
extern int g_004b5c6c; /* height        */
extern int g_004b5c70; /* width  - 1    */
extern int g_004b5c74; /* height - 1    */
extern int g_004b5c78; /* width  (copy) */
extern int g_004b5c7c; /* height (copy) */
extern int g_004b5c88; /* mode          */
extern int g_00510584; /* display-initialized flag */
extern int g_00546ac8; /* video/fullscreen flag read at entry */

extern char g_007a0884;
extern char g_007a0885;
extern char g_007a0886;
extern int g_007a09bc; /* primary surface handle */
extern int g_008d0f80;
extern int g_008d2fa4;

/* singleton display object at 0xa86160 (`this` passed in ECX) */
extern int g_00a86160[];

extern void __fastcall fn_45c950(int *self, int width, int height, int mode, int flag);
extern int __fastcall fn_45d6d0(int *self, int width, int height, int mode, int bpp);
extern void __fastcall fn_462dd0(int surface);
extern int __fastcall fn_4817d0(void);
extern int __fastcall fn_4818b0(void);

int __fastcall t_470850(int width, int height, int mode)
{
    int vidflag = g_00546ac8;

    g_004b5c70 = width - 1;
    g_004b5c74 = height - 1;
    g_004b5c68 = width;
    g_004b5c6c = height;
    g_004b5c78 = width;
    g_004b5c7c = height;
    g_004b5c88 = mode;
    g_00510584 = 0;

    if (vidflag != 0) {
        fn_45c950(g_00a86160, width, height, mode, 0x101);
        g_00510584 = 1;
    } else {
        fn_45c950(g_00a86160, width, height, mode, 1);
        g_00510584 = 0;
    }

    g_007a09bc = fn_45d6d0(g_00a86160, g_004b5c68, g_004b5c6c, g_004b5c88, 8);
    fn_462dd0(g_007a09bc);
    g_008d2fa4 = fn_4817d0();
    g_008d0f80 = fn_4818b0();
    g_007a0884 = 0;
    g_007a0885 = 0;
    g_007a0886 = 0;
    return 1;
}
