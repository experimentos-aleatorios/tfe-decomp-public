/*
 * probes/r_435210/cand.c -- Clean C reconstruction of 0x00435210
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435210..0x00435220 (TU 18, 13 B code / 16 B span).
 * - Semantics: Clears two global byte flags at 0x00a3723c and 0x00a37246.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned char g_00a3723c;
extern unsigned char g_00a37246;

void __fastcall t_435210(void)
{
    g_00a3723c = 0;
    g_00a37246 = 0;
}
