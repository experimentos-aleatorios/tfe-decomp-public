/*
 * probes/r_448fe0/READABLE.c -- Clean C reconstruction of 0x00448fe0 (18 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00448fe0..0x00448ff2 (TU 24, GAME).
 * - Semantics: Resets three global state variables to zero.
 * - Globals: g_004c651c, g_004c6520, g_004c6524 (all int).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (32/32 B span, 18 B code, 0 differing), lawcheck CLEAN, verify PLANT OK.
 */

extern int g_004c651c;
extern int g_004c6520;
extern int g_004c6524;

void __fastcall t_448fe0(void)
{
    g_004c651c = 0;
    g_004c6520 = 0;
    g_004c6524 = 0;
}
