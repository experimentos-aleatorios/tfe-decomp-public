/*
 * probes/r_471eb0/READABLE.c -- Clean C reconstruction of 0x00471eb0 (11 B + 5 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471eb0..0x00471ec0 (TU 30, GAME region).
 * - Semantics: Sets the global flag at 0x00a86738 to 1 and returns.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing bytes, lawcheck --strict-code CLEAN, verify PLANT OK.
 */

extern int g_00a86738;

void __fastcall t_471eb0(void)
{
    g_00a86738 = 1;
}
