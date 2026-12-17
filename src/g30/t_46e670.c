/*
 * probes/r_46e670/READABLE.c -- Clean C reconstruction of 0x0046e670 (14 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e670..0x0046e67d (GAME / TU 30).
 * - Semantics: Forwards global dword at 0x00a86160 to callee 0x0045d8a0, returns 0.
 * - Inputs: g_00a86160 (int global); Output: 0 (eax zeroed).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern int g_00a86160;
extern void __fastcall fn_45d8a0(int v);

int __fastcall t_46e670(void)
{
    fn_45d8a0(g_00a86160);
    return 0;
}
