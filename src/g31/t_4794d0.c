/*
 * probes/r_4794d0/cand.c -- Clean C reconstruction of 0x004794d0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004794d0..0x004794da (10 B code, 16 B span)
 * - Semantics: calls fn_458380(), then tail-calls fn_458060().
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_458380(void);
extern void __fastcall fn_458060(void);

void __fastcall t_4794d0(void)
{
    fn_458380();
    fn_458060();
}
