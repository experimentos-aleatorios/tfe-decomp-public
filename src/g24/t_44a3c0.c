/*
 * probes/r_44a3c0/cand.c -- Clean C reconstruction of 0x0044a3c0 (11 B + 5 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044a3c0..0x0044a3d0 (TU 24, GAME).
 * - Semantics: Stores 0x000b0644 into global g_00a371d0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a371d0;

void __fastcall t_44a3c0(void)
{
    g_00a371d0 = 0x000b0644;
}
