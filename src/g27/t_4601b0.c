/*
 * probes/r_4601b0/cand.c -- Clean C reconstruction of 0x004601b0 (5 B code + 11 B align = 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004601b0 (TU 27, GAME).
 * - Semantics: Tail-call thunk that jumps to fn_4601c0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_4601c0(void);

void __fastcall t_4601b0(void)
{
    fn_4601c0();
}
