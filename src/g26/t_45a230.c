/*
 * probes/r_45a230/READABLE.c -- Clean C reconstruction of 0x0045a230 (7 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a230 (GAME / TU 26, leaf, 1 direct caller).
 * - Semantics: Returns 16-bit value at 0x004b5e98 (AX = [0x4b5e98]).
 * - Globals: g_004b5e98 (unsigned short).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern unsigned short g_004b5e98;

unsigned short __fastcall t_45a230(void)
{
    return g_004b5e98;
}
