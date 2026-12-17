/*
 * probes/r_454640/cand.c -- Clean C reconstruction of 0x00454640 (10 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454640 (TU 26, GAME).
 * - Semantics: Calls fn_454650 then tail-calls fn_454690.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_454650(void);
extern void __fastcall fn_454690(void);

void __fastcall t_454640(void)
{
    fn_454650();
    fn_454690();
}
