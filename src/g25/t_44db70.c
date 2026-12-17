/*
 * probes/r_44db70/READABLE.c -- Clean C reconstruction of 0x0044db70 (31 B + 1 B nop = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044db70..0x0044db90 (TU 25, GAME).
 * - Semantics: Caches g_004c6540 into g_004c6554, clears g_004c652c,
 *   and sets g_00a371a4 to 5.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_004c652c;
extern int g_004c6540;
extern int g_004c6554;
extern int g_00a371a4;

void __fastcall t_44db70(void)
{
    int v = g_004c6540;
    g_004c652c = 0;
    g_004c6554 = v;
    g_00a371a4 = 5;
}
