/*
 * probes/r_410d10/cand.c -- Clean C reconstruction of 0x00410d10 (5 B + 11 B pad = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00410d10..0x00410d20 (TU 0, GAME).
 * - Semantics: Tail-call thunk to fn_40bb70 (0x0040bb70).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_40bb70(void);

void __fastcall t_410d10(void)
{
    fn_40bb70();
}
