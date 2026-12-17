/*
 * probes/r_458540/cand.c -- Clean C reconstruction of 0x00458540 (5 B + 11 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458540..0x00458550 (TU 26, 5 B code / 16 B span).
 * - Semantics: Tail-jump thunk to 0x00458550.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_458550(void);

void __fastcall t_458540(void)
{
    fn_458550();
}
