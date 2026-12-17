/*
 * probes/r_46e650/READABLE.c -- Clean C reconstruction of 0x0046e650 (19 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e650..0x0046e670 (TU 30).
 * - Semantics: __fastcall function taking an int in ECX. If arg == 1, sets global
 *   g_007a0338 to 1; otherwise does nothing.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_007a0338;

void __fastcall t_46e650(int arg)
{
    switch (arg) {
    case 0:
        return;
    case 1:
        g_007a0338 = 1;
        return;
    }
}
