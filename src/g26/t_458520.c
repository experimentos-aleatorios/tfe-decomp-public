/*
 * probes/r_458520/cand.c -- Clean C reconstruction of 0x00458520
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458520..0x00458530 (TU 26, 5 B code / 16 B span).
 * - Semantics: Tail-call thunk to fn_458530.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_458530(void);

void __fastcall t_458520(void)
{
    fn_458530();
}
