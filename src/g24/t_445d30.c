/*
 * probes/r_445d30/cand.c -- Clean C reconstruction of 0x00445d30 (11 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00445d30..0x00445d3b (TU 24).
 * - Semantics: Sets global g_00a2d810 to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a2d810;

void __fastcall t_445d30(void)
{
    g_00a2d810 = 0;
}
