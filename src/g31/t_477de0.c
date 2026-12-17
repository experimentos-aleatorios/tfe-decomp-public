/*
 * cand.c -- Clean C reconstruction of 0x00477de0 (5 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477de0..0x00477df0 (TU 31, 5 B jmp + 11 B nop padding).
 * - Semantics: Tail-call trampoline to 0x00477df0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_477df0(void);

void __fastcall t_477de0(void)
{
    fn_477df0();
}
