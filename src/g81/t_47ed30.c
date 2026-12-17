/*
 * probes/r_47ed30/READABLE.c -- Clean C reconstruction of 0x0047ed30 (23 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047ed30..0x0047ed47 (TU 81, 23 B code, 32 B span).
 * - Semantics: Clears four globals at 0x008d0f04/08/0c/10 to zero.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_008d0f04;
extern int g_008d0f08;
extern int g_008d0f0c;
extern int g_008d0f10;

void __fastcall t_47ed30(void)
{
    g_008d0f08 = 0;
    g_008d0f04 = 0;
    g_008d0f0c = 0;
    g_008d0f10 = 0;
}
