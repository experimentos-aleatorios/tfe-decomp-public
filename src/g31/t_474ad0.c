/*
 * probes/r_474ad0/READABLE.c -- Clean C reconstruction of 0x00474ad0 (48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00474ad0..0x00474b00 (TU 31, 48 B).
 * - Semantics: If the g_007a1230 flag is set, read GetTickCount(), compute the
 *   delta from g_007a1228, clear the flag, and accumulate the delta into
 *   g_007a122c. Otherwise do nothing.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_007a1228;
extern int g_007a122c;
extern int g_007a1230;

__declspec(dllimport) unsigned long __stdcall GetTickCount(void);

void __fastcall t_474ad0(void)
{
    int delta;

    if (g_007a1230 != 0) {
        delta = (int)GetTickCount() - g_007a1228;
        g_007a1230 = 0;
        g_007a122c += delta;
    }
}
