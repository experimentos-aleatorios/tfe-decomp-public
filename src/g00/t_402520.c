/*
 * probes/r_402520/cand.c -- Clean C reconstruction of 0x00402520 (5 B + 11 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00402520..0x00402530 (TU 0, 5 B jmp + NOP padding).
 * - Semantics: Tail-call thunk that jumps to fn_402390.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_402390(void);

void __fastcall t_402520(void)
{
    fn_402390();
}
