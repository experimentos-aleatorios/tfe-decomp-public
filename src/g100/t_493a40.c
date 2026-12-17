/*
 * probes/r_493a40/READABLE.c -- Clean C reconstruction of 0x00493a40 (28 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493a40..0x00493a5c (TU 100, GAME).
 * - Semantics: Thin __fastcall wrapper that calls fn_493a00 twice on the same
 *   object: first with arg=0xFF, then with the caller's arg.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 28 B code, 0 differing bytes, lawcheck
 *   --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_493a00(void *obj, int arg);

void __fastcall t_493a40(void *obj, int arg)
{
    fn_493a00(obj, 0xFF);
    fn_493a00(obj, arg);
}
