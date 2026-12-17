/*
 * probes/r_46dc80/READABLE.c -- Clean C reconstruction of 0x0046dc80 (31 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046dc80..0x0046dca0 (TU 29, GAME).
 * - Semantics: Thin wrapper that loads global 0x00a86160 into ECX, zeroes EDX,
 *   and calls fn_45e470 with constant arguments (0x1b8, 0x280, 0x1df, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 31/31 B code, 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern void *g_00a86160;
extern void __fastcall fn_45e470(void *ecx, int edx, int a, int b, int c, int d);

void __fastcall t_46dc80(void)
{
    fn_45e470(g_00a86160, 0, 0x1b8, 0x280, 0x1df, 0);
}
