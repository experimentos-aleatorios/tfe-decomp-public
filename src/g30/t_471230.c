/*
 * probes/r_471230/READABLE.c -- Clean C reconstruction of 0x00471230
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471230..0x00471251 (33 B code / 48 B span, TU 30).
 * - Semantics: __fastcall wrapper around fn_49e4f0(a, b, c, 0x180).
 *   The third argument c is 0x20 when (b & 0x103) == 0, otherwise 0x10.
 *   This is the readable form of the original neg/sbb/and al,0xF0/add sequence:
 *   negating a nonzero masked value sets CF, so sbb yields -1; masking the low
 *   byte with 0xF0 preserves 0xFFFFFFF0 (= -16) and adding 0x20 produces 0x10.
 * - Inputs: a (ECX), b (EDX). Output: none (call result is discarded).
 * - Callee: fn_49e4f0 (0x0049e4f0), __cdecl, pops its own four arguments;
 *   the wrapper's stack adjustment balances the call.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B built, 0 differing bytes vs. target, one call
 *   relocation at the expected offset, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __cdecl fn_49e4f0(int a, int b, int c, int d);

void __fastcall t_471230(int a, int b)
{
    int c;

    c = (b & 0x103) ? 0x10 : 0x20;
    fn_49e4f0(a, b, c, 0x180);
}
