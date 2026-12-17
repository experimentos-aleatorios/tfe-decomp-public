/*
 * probes/r_4749a0/READABLE.c -- Clean C reconstruction of 0x004749a0 (13 B + 3 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004749a0..0x004749af (TU 31, GAME region).
 * - Semantics: Zeroes two global int variables at 0x007a0c18 and 0x007a121c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern int g_007a0c18;
extern int g_007a121c;

void __fastcall t_4749a0(void)
{
    g_007a0c18 = 0;
    g_007a121c = 0;
}
