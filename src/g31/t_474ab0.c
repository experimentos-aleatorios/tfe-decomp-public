/*
 * probes/r_474ab0/READABLE.c -- Clean C reconstruction of 0x00474ab0 (22 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00474ab0..0x00474ac6 (TU 31, 22 B code / 32 B span).
 * - Semantics: Reads the system tick count via GetTickCount() and stores it in
 *   g_007a1228, then sets g_007a1230 to 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 22/22 B code, 32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */
#include <windows.h>

extern unsigned long g_007a1228;
extern int g_007a1230;

void __fastcall t_474ab0(void)
{
    g_007a1228 = GetTickCount();
    g_007a1230 = 1;
}
