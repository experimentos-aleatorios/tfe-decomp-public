/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004441c0..0x004441d0 (5 B code + padding = 16 B span)
 * - Semantics: tail-call thunk to fn_444310.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_444310(void);

void __fastcall t_4441c0(void)
{
    fn_444310();
}
