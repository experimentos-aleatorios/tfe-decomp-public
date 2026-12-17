/*
 * probes/r_46f560/READABLE.c -- Clean C reconstruction of 0x0046f560 (72 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f560..0x0046f5a8 (TU 30, GAME).
 * - Semantics: Closes the registry key if open. If g_007a0558 is 0, reports an
 *   error via fn_45b2b0(0, g_004b8b44) and returns 0. Otherwise flushes and
 *   closes g_007a0550 via IAT imports g_004aa008/g_004aa014, clears g_007a0558,
 *   and returns (RegCloseKey result == 0).
 * - Globals: g_007a0558 (registry-open flag), g_007a0550 (HKEY handle).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern int g_007a0558;
extern void *g_007a0550;
extern const char g_004b8b44[];

extern void __cdecl fn_45b2b0(int, const char *);
extern long (__stdcall *g_004aa008)(void *);
extern long (__stdcall *g_004aa014)(void *);

int __fastcall t_46f560(void)
{
    long result;

    if (g_007a0558 == 0) {
        fn_45b2b0(0, g_004b8b44);
        return 0;
    }

    g_004aa008(g_007a0550);
    result = g_004aa014(g_007a0550);
    g_007a0558 = 0;
    return result == 0;
}
