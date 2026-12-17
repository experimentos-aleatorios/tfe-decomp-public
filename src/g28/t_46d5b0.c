/*
 * probes/r_46d5b0/READABLE.c -- Clean C reconstruction of 0x0046d5b0 (13 B + 3 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d5b0..0x0046d5bd (TU 28, GAME); first 13 B of a 16 B span,
 *   the trailing 3 B being `nop` alignment padding.
 * - Semantics: resets two engine state words to zero (two `int` globals cleared to 0)
 *   and returns. No arguments, no return value, no stack frame, no callees.
 * - Codegen: MSVC folds `x = 0; y = 0;` into `xor eax,eax` + two absolute stores
 *   (`mov [0x00a83cf8],eax`, `mov [0x00a842b8],eax`, `ret`) — 13 B exactly.
 * - Globals: `g_00a83cf8`, `g_00a842b8` (both 32-bit ints in .data).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_00a83cf8;
extern int g_00a842b8;

void __fastcall t_46d5b0(void)
{
    g_00a83cf8 = 0;
    g_00a842b8 = 0;
}
