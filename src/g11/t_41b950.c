/*
 * probes/r_41b950/cand.c -- Clean C reconstruction of 0x0041b950 (5 B + 11 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b950..0x0041b960 (TU 11, 5 B code / 16 B span).
 * - Semantics: Tail-call thunk that jumps to fn_458320 (0x00458320).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_458320(void);

void __fastcall t_41b950(void)
{
    fn_458320();
}
