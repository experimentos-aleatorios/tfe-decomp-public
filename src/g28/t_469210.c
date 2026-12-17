/*
 * probes/r_469210/cand.c -- Clean C reconstruction of 0x00469210
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469210..0x00469220 (5 B code + 11 B nop padding = 16 B span).
 * - Semantics: Tail-call thunk forwarding to 0x00469220.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_469220(void);

void __fastcall t_469210(void)
{
    fn_469220();
}
