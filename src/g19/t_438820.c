/*
 * probes/r_438820/cand.c -- Clean C reconstruction of 0x00438820 (11 B + 5 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00438820..0x00438830 (TU 19, 11 B code, 16 B span).
 * - Semantics: Sets global g_00a36684 to 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py + lawcheck --strict-code + verify.py --plant.
 */

extern unsigned int g_00a36684;

void __fastcall t_438820(void)
{
    g_00a36684 = 1;
}
