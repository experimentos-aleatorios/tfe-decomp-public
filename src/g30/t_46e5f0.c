/*
 * probes/r_46e5f0/READABLE.c -- Clean C reconstruction of 0x0046e5f0 (21 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e5f0..0x0046e605 (TU 30, GAME).
 * - Semantics: calls fn_46e990(), then fn_45ea90(g_00a83cf4), then tail-calls fn_46d5c0().
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 21/21 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_46e990(void);
extern void __fastcall fn_45ea90(void *p);
extern void __fastcall fn_46d5c0(void);
extern void *g_00a83cf4;

void __fastcall t_46e5f0(void)
{
    fn_46e990();
    fn_45ea90(g_00a83cf4);
    fn_46d5c0();
}
