/*
 * probes/r_458480/READABLE.c -- Clean C reconstruction of 0x00458480
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458480..0x00458497 (23 B code, 32 B span).
 * - Semantics: __fastcall function taking an int in ECX. Calls fn_45e8a0(),
 *   stores its return value in g_004c6914, stores the ECX argument in g_00534a54,
 *   then returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern int g_004c6914;
extern int g_00534a54;
extern int __fastcall fn_45e8a0(void);

int __fastcall t_458480(int arg)
{
    g_004c6914 = fn_45e8a0();
    g_00534a54 = arg;
    return 0;
}
