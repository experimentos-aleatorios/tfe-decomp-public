/*
 * probes/r_4582d0/cand.c -- Clean C reconstruction of 0x004582d0 (5 B + 11 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004582d0..0x004582e0 (TU 26, 5 B code / 16 B span).
 * - Semantics: Tail-call thunk to 0x0046c5d0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_46c5d0(void);

void __fastcall t_4582d0(void)
{
    fn_46c5d0();
}
