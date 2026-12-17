/*
 * probes/r_46e640/cand.c -- Clean C reconstruction of 0x0046e640
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e640..0x0046e64b (TU 30, 11 B code / 16 B span).
 * - Semantics: Tail-calls fn_45d840 with global g_007a0330.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void *g_007a0330;
extern void __fastcall fn_45d840(void *obj);

void __fastcall t_46e640(void)
{
    fn_45d840(g_007a0330);
}
