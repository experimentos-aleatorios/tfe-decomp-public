/*
 * probes/r_458c40/READABLE.c -- Clean C reconstruction of 0x00458c40 (23 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458c40..0x00458c57 (TU 26, GAME).
 * - Semantics: __fastcall taking an int in ECX; stores it to g_00534a6c and
 *   converts it to float in g_00534a60. The stack temp/spill matches a local
 *   int variable.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 23/23 code bytes, 32/32 span bytes, 0 differing, lawcheck
 *   --strict-code CLEAN, verify --plant PLANT OK.
 */

extern int g_00534a6c;
extern float g_00534a60;

void __fastcall t_458c40(int value)
{
    g_00534a6c = value;
    g_00534a60 = (float)value;
}
