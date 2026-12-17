/*
 * probes/r_469630/cand.c -- Clean C reconstruction of 0x00469630 (10 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469630..0x0046963a (TU 28).
 * - Semantics: Calls fn_469640 then tail-calls fn_469660.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_469640(void);
extern void __fastcall fn_469660(void);

void __fastcall t_469630(void)
{
    fn_469640();
    fn_469660();
}
