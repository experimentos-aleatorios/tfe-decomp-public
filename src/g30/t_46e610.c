/*
 * probes/r_46e610/READABLE.c -- Clean C reconstruction of 0x0046e610 (40 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e610..0x0046e640 (TU 30, GAME).
 * - Semantics: Snapshots g_00a86160 into g_00a842b0, then calls fn_45d6d0 on
 *   &g_00a86160 with arguments (0x140, 0xF0, 0x10, 8) and stores the returned
 *   pointer in g_007a0330.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void *g_00a86160;
extern void *g_00a842b0;
extern void *g_007a0330;

extern void *__fastcall fn_45d6d0(void *this_, int a2, int a3, int a4, int a5);

void __fastcall t_46e610(void)
{
    g_00a842b0 = g_00a86160;
    g_007a0330 = fn_45d6d0(&g_00a86160, 0x140, 0xF0, 0x10, 8);
}
