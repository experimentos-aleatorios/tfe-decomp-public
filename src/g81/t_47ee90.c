/*
 * probes/r_47ee90/cand.c -- Clean C reconstruction of 0x0047ee90 (5 B + 11 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047ee90..0x0047eea0 (TU 81, GAME).
 * - Semantics: Tail-call thunk forwarding to 0x0047ed50.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_47ed50(void);

void __fastcall t_47ee90(void)
{
    fn_47ed50();
}
