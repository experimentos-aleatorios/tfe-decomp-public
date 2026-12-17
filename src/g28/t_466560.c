/*
 * probes/r_466560/READABLE.c -- Clean C reconstruction of 0x00466560
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466560..0x00466577 (23 B code, 32 B span incl. padding).
 * - Semantics: Clears four global integer state variables to zero.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_0069e258;
extern int g_0069e25c;
extern int g_0069e260;
extern int g_0069e264;

void __fastcall t_466560(void)
{
    g_0069e25c = 0;
    g_0069e258 = 0;
    g_0069e260 = 0;
    g_0069e264 = 0;
}
