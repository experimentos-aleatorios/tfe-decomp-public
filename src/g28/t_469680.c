/*
 * probes/r_469680/READABLE.c -- Clean C reconstruction of 0x00469680 (33 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469680..0x004696b0 (TU 28, 33 B code + 15 B nop padding).
 * - Semantics: Clears six global state variables to zero.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_0079ed9c;
extern int g_0079eda0;
extern int g_0079eda4;
extern int g_0079eda8;
extern int g_0079edac;
extern int g_0079edb0;

void __fastcall t_469680(void)
{
    g_0079eda0 = 0;
    g_0079eda8 = 0;
    g_0079edac = 0;
    g_0079ed9c = 0;
    g_0079eda4 = 0;
    g_0079edb0 = 0;
}
