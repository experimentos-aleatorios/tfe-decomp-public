/*
 * probes/r_462720/READABLE.c -- Clean C reconstruction of 0x00462720 (33 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462720..0x00462741 (TU 27, GAME).
 * - Semantics: __fastcall function taking two pointer args. Calls fn_45d400()
 *   (no args observed in call site), then calls fn_4625f0 on the first arg (ECX)
 *   and fn_4625f0 on the second arg (EDX), and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_45d400(void);
extern void __fastcall fn_4625f0(void *p);

int __fastcall t_462720(void *a, void *b)
{
    fn_45d400();
    fn_4625f0(a);
    fn_4625f0(b);
    return 1;
}
