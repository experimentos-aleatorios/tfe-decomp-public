/*
 * probes/r_45a170/READABLE.c -- Clean C reconstruction of 0x0045a170
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a170..0x0045a1b0 (TU 26, 49 B code / 64 B span).
 * - Semantics: Clamp a signed short parameter to [0, 0x80] and store the
 *   sign-extended result as an int to global g_004b5e94.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 49 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_004b5e94;

void __fastcall t_45a170(short value)
{
    if (value < 0) {
        value = 0;
    }
    if (value > 0x80) {
        value = 0x80;
    }
    g_004b5e94 = value;
}
