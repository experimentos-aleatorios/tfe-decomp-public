/*
 * probes/r_45a000/READABLE.c -- Clean C reconstruction of 0x0045a000 (19 B + 13 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a000..0x0045a013 (TU 26).
 * - Semantics: If input value is negative, return 0. Otherwise store the value
 *   to global g_004b5fa0 and return 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_004b5fa0;

int __fastcall t_45a000(int value)
{
    if (value < 0) {
        return 0;
    }
    g_004b5fa0 = value;
    return 1;
}
