/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471170..0x00471180 (5 B code + 11 B NOP align).
 * - Semantics: Tail-call thunk to fn_46f870.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_46f870(void);

void __fastcall t_471170(void)
{
    fn_46f870();
}
