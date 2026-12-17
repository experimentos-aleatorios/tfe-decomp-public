/*
 * probes/r_469270/READABLE.c -- Clean C reconstruction of 0x00469270 (254 B code / 256 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469270..0x00469370 (TU 28, GAME).
 * - Semantics: Per-frame HUD/draw entry point.
 *   1. Calls fn_477b80() (memory accounting) and snapshots g_004c01d0 into g_007bce68.
 *   2. If g_006aec00 (show-memory-stats flag) is set, formats three status lines
 *      into a 256-byte stack buffer with fn_49c8f0 (sprintf) and blits each one
 *      through the virtual method at g_005ea754+0x118 at x = 0x140 and
 *      y = 10 / 20 / 30:
 *        - "memory uploaded  %dko"  -> g_007a1884 / 1024
 *        - "memory missing   %dko"  -> g_007a1880 / 1024
 *        - "free texture mem %dko"  -> fn_47b580() >> 10
 *   3. If g_00546ac8 (viewport active) is set, blits the viewport object
 *      g_006aebe8 with fn_45e1f0(vp, g_00a86160, 0, 0, vp->w - 1, vp->h - 1, 0, 0, 0).
 *   4. Returns 0.
 * - Globals/structs: g_006aebe8 points to a viewport object with int width at +4
 *   and int height at +8; g_00a86160 is the screen surface pointer; the format
 *   strings are referenced in place at g_004b7dc0 / g_004b7dd8 / g_004b7df0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (built 256 B / target 254 B, 0 differing bytes),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern int g_004c01d0;
extern int g_007bce68;
extern int g_006aec00;
extern int g_007a1884;
extern int g_007a1880;
extern int g_00546ac8;
extern void *g_005ea754;

typedef struct Viewport469270 {
    char pad0[4];
    int w; /* +4 */
    int h; /* +8 */
} Viewport469270;

extern Viewport469270 *g_006aebe8;
extern void *g_00a86160;

extern const char g_004b7dc0[]; /* "free texture mem %dko" */
extern const char g_004b7dd8[]; /* "memory missing   %dko" */
extern const char g_004b7df0[]; /* "memory uploaded  %dko" */

extern void __fastcall fn_477b80(void);
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);
extern unsigned int __fastcall fn_47b580(void);
extern void __fastcall fn_45e1f0(void *dst, void *surface, int x, int y, int w, int h,
                                 int sx, int sy, int mode);

typedef void (__fastcall *R469270DrawFn)(char *buf, int x, int y);

int __fastcall t_469270(void)
{
    char buf[256];

    fn_477b80();
    g_007bce68 = g_004c01d0;

    if (g_006aec00 != 0) {
        fn_49c8f0(buf, g_004b7df0, g_007a1884 / 1024);
        (*(R469270DrawFn *)((char *)g_005ea754 + 0x118))(buf, 0x140, 10);

        fn_49c8f0(buf, g_004b7dd8, g_007a1880 / 1024);
        (*(R469270DrawFn *)((char *)g_005ea754 + 0x118))(buf, 0x140, 20);

        fn_49c8f0(buf, g_004b7dc0, fn_47b580() >> 10);
        (*(R469270DrawFn *)((char *)g_005ea754 + 0x118))(buf, 0x140, 30);
    }

    if (g_00546ac8 != 0) {
        Viewport469270 *vp = g_006aebe8;
        fn_45e1f0(vp, g_00a86160, 0, 0, vp->w - 1, vp->h - 1, 0, 0, 0);
    }

    return 0;
}
