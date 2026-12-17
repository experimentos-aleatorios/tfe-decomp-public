/*
 * probes/r_44f620/READABLE.c -- Clean C reconstruction of 0x0044f620 (23 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044f620..0x0044f637 (TU 26, 23 B code / 32 B span with padding).
 * - Semantics: Increments two global counters at 0x004c6554 and 0x004c653c.
 * - Globals: g_004c6554, g_004c653c (both int counters).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_004c6554;
extern int g_004c653c;

void __fastcall t_44f620(void)
{
    g_004c6554++;
    g_004c653c++;
}
