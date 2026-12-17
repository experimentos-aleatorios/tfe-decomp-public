/*
 * probes/r_46b280/cand.c -- Clean C reconstruction of 0x0046b280 (5 B + 11 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b280..0x0046b290 (TU 28, GAME).
 * - Semantics: Tail-call thunk that jumps to fn_46bf10.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_46bf10(void);

void __fastcall t_46b280(void)
{
    fn_46bf10();
}
