/*
 * probes/r_4699f0/READABLE.c -- Clean C reconstruction of 0x004699f0 (71 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004699f0..0x00469a40 (TU 28, GAME).
 * - Semantics: Conditional cleanup/dispatch over three global slots. If g_0079eda0
 *   is set, calls fn_4696b0() then fn_469740(g_0073ec10, g_0079eda0). If g_0079eda4
 *   is set, calls fn_469910(g_0077ec10, g_0079eda4). If g_0079eda8 is set, tail-calls
 *   fn_469910(g_0075ac10, g_0079eda8).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void *g_0079eda0;
extern void *g_0079eda4;
extern void *g_0079eda8;

extern unsigned char g_0073ec10[];
extern unsigned char g_0077ec10[];
extern unsigned char g_0075ac10[];

extern void __fastcall fn_4696b0(void);
extern void __fastcall fn_469740(void *dst, void *src);
extern void __fastcall fn_469910(void *dst, void *src);

void __fastcall t_4699f0(void)
{
    if (g_0079eda0 != 0) {
        fn_4696b0();
        fn_469740(g_0073ec10, g_0079eda0);
    }
    if (g_0079eda4 != 0) {
        fn_469910(g_0077ec10, g_0079eda4);
    }
    if (g_0079eda8 != 0) {
        fn_469910(g_0075ac10, g_0079eda8);
    }
}
