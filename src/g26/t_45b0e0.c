/*
 * probes/r_45b0e0/READABLE.c -- Clean C reconstruction of 0x0045b0e0 (82 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045b0e0..0x0045b140 (TU 26, GAME).
 * - Semantics: Fast-close path for a file handle passed in ECX. If global
 *   g_00546af8 is set and fn_470ec0() reports ready, attempts fn_471020(p);
 *   on failure reports "Fast File Close" via fn_45b2b0(0, g_004b6204), then
 *   returns 1. Otherwise falls back to fn_471260(p); if result < 0 reports
 *   error via fn_45b2b0(10, 0), and returns the result.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00546af8;
extern const char g_004b6204[];

extern int __fastcall fn_470ec0(void);
extern int __fastcall fn_471020(void *p);
extern int __fastcall fn_471260(void *p);
extern void __cdecl fn_45b2b0(int a, int b);

int __fastcall t_45b0e0(void *p)
{
    if (g_00546af8 != 0) {
        if (fn_470ec0() != 0) {
            if (fn_471020(p) == 0) {
                fn_45b2b0(0, (int)g_004b6204);
            }
            return 1;
        }
    }

    {
        int result = fn_471260(p);
        if (result < 0) {
            fn_45b2b0(10, 0);
        }
        return result;
    }
}
