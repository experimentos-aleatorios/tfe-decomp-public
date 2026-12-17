/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c310..0x0045c320 (5 B code + 11 B nop padding = 16 B span).
 * - Semantics: Tail-call thunk to fn_471c40.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_471c40(void);

void __fastcall t_45c310(void)
{
    fn_471c40();
}
