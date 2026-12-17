/*
 * probes/r_476d80/cand.c -- Clean C reconstruction of 0x00476d80 (5 B + 11 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00476d80..0x00476d90 (TU 31, 5 B code / 16 B span).
 * - Semantics: Tail-call thunk that jumps to fn_476d90.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_476d90(void);

void __fastcall t_476d80(void)
{
    fn_476d90();
}
