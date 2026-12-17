/*
 * probes/r_462200/READABLE.c -- Clean C reconstruction of 0x00462200
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462200..0x00462232 (50 B code / 64 B span, TU 27).
 * - Semantics: Iterates over 32-entry pointer table g_005db368; for each
 *   non-null entry calls fn_45f780(entry) with the entry in ECX (__fastcall).
 *   Then clears globals g_007a1880 and g_007a1884 to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern void *g_005db368[32];
extern int g_007a1880;
extern int g_007a1884;

extern void __fastcall fn_45f780(void *p);

void __fastcall t_462200(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (g_005db368[i] != 0) {
            fn_45f780(g_005db368[i]);
        }
    }

    g_007a1880 = 0;
    g_007a1884 = 0;
}
