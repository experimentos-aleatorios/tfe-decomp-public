/*
 * probes/r_401270/READABLE.c -- Clean C reconstruction of 0x00401270 (7 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401270..0x00401280 (TU 0).
 * - Semantics: Stores fastcall argument (ECX) into global int at 0x00a73300, then returns.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 7/7 B code, 16 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern int g_00a73300;

void __fastcall t_401270(int value)
{
    g_00a73300 = value;
}
