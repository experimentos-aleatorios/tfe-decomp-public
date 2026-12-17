/*
 * probes/r_46b250/READABLE.c -- Clean C reconstruction of 0x0046b250 (21 B + 11 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b250..0x0046b270 (TU 28, GAME).
 * - Semantics: Calls fn_46b6f0(), stores its return value in g_00a8673c,
 *   and clears g_00a86734 to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern int g_00a86734;
extern int g_00a8673c;
extern int __fastcall fn_46b6f0(void);

void __fastcall t_46b250(void)
{
    g_00a8673c = fn_46b6f0();
    g_00a86734 = 0;
}
