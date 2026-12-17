/*
 * probes/r_401330/cand.c -- Candidate reconstruction of 0x00401330
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401330..0x0040133c (TU 0).
 * - Semantics: Calls fn_458330(8, 0, 0) using __fastcall (ECX=8, EDX=0, stack=0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_458330(unsigned char a, int b, int c);

void __fastcall t_401330(void)
{
    fn_458330(8, 0, 0);
}
