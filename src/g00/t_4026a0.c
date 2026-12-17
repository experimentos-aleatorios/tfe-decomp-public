/*
 * probes/r_4026a0/cand.c -- Clean C reconstruction of 0x004026a0 (5 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004026a0..0x004026b0 (TU 0, GAME).
 * - Semantics: Tail-call thunk that jumps to fn_458300.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_458300(void);

void __fastcall t_4026a0(void)
{
    fn_458300();
}
