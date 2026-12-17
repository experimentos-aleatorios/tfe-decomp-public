/*
 * probes/r_41b9e0/READABLE.c -- Clean C reconstruction of 0x0041b9e0 (22 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b9e0..0x0041ba00 (TU 11).
 * - Semantics: Calls fn_41b960(0, 0) (ecx/edx cleared), then zeroes two globals
 *   g_00a5c228 and g_00a5c22c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 22/22 B code, 32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern int g_00a5c228;
extern int g_00a5c22c;

extern void __fastcall fn_41b960(int a, int b);

void __fastcall t_41b9e0(void)
{
    fn_41b960(0, 0);
    g_00a5c228 = 0;
    g_00a5c22c = 0;
}
