/*
 * probes/r_4546b0/cand.c -- Clean C reconstruction of 0x004546b0 (5 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004546b0 (TU 26, GAME).
 * - Semantics: Tail-call trampoline to 0x004546c0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_4546c0(void);

void __fastcall t_4546b0(void)
{
    fn_4546c0();
}
