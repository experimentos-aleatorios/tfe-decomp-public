/*
 * probes/r_469240/cand.c -- Clean C reconstruction of 0x00469240 (5 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469240..0x00469245 (TU 28, GAME).
 * - Semantics: Tail-call thunk that jumps to fn_469250.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_469250(void);

void __fastcall t_469240(void)
{
    fn_469250();
}
