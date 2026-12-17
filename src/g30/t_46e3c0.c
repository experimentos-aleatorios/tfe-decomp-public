/*
 * probes/r_46e3c0/cand.c -- Clean C reconstruction of 0x0046e3c0 (11 B + 5 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e3c0..0x0046e3d0 (TU 30, GAME).
 * - Semantics: Tail-calls fn_45d8a0 with &g_00a86160 as first (fastcall/ecx) argument.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int g_00a86160;
extern void __fastcall fn_45d8a0(unsigned int p);

void __fastcall t_46e3c0(void)
{
    fn_45d8a0(g_00a86160);
}
