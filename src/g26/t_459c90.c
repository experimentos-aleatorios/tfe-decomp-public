/*
 * probes/r_459c90/cand.c -- Clean C reconstruction of 0x00459c90 (5 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459c90..0x00459c95 (TU 26, 5 B code + NOP padding to 16 B span).
 * - Semantics: Tail-call thunk that jumps to fn_46cd30.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_46cd30(void);

void __fastcall t_459c90(void)
{
    fn_46cd30();
}
