/*
 * probes/r_468f40/READABLE.c -- Clean C reconstruction of 0x00468f40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00468f40..0x00468fa0 (92 B code / 96 B span, TU 28, GAME).
 * - Semantics: If fn_47b5c0() returns 0, returns 0. Otherwise reads a counter
 *   via fn_47b580(); if (double)counter < g_004aa3f8, calls fn_47b870() and
 *   logs v/1024 through fn_45b3c0(g_004b7d3c, ...). Then calls fn_468fa0(),
 *   fn_47b870(), and returns 1.
 * - Globals: g_004aa3f8 (double threshold), g_004b7d3c (extern char data/format).
 * - Callees: fn_45b3c0 (__cdecl), fn_468fa0/47b580/47b5c0/47b870 (__fastcall).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 92 B code, differing=0, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern double g_004aa3f8;
extern char g_004b7d3c[];

extern int __cdecl fn_45b3c0(char *fmt, int val);
extern void __fastcall fn_468fa0(void);
extern int __fastcall fn_47b580(void);
extern int __fastcall fn_47b5c0(void);
extern int __fastcall fn_47b870(void);

int __fastcall t_468f40(void)
{
    int v;

    if (!fn_47b5c0())
        return 0;

    v = fn_47b580();
    if ((double)v < g_004aa3f8) {
        fn_47b870();
        fn_45b3c0(g_004b7d3c, v / 1024);
    }

    fn_468fa0();
    fn_47b870();
    return 1;
}
