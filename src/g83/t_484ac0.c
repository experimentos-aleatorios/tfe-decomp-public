/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484ac0..0x00484ad0 (TU 83, 5 B code / 16 B span).
 * - Semantics: Tail-call thunk to fn_4938f0.
 * - Signature: void __cdecl t_484ac0(void).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void fn_4938f0(void);

void t_484ac0(void)
{
    fn_4938f0();
}