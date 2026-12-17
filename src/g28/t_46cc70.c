/*
 * probes/r_46cc70/cand.c -- Clean C reconstruction of 0x0046cc70 (5 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046cc70..0x0046cc75 (TU 28, GAME).
 * - Semantics: Tail-call thunk that jumps to fn_46cc40.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_46cc40(void);

void __fastcall t_46cc70(void)
{
    fn_46cc40();
}
