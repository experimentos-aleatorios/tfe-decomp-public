/*
 * probes/r_4707d0/READABLE.c -- Clean C reconstruction of 0x004707d0 (31 B + 1 B nop = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004707d0..0x004707f0 (TU 30, GAME).
 * - Semantics: Clears g_007a0948, calls fn_45cad0(g_00a86160, fn_4707f0),
 *   and returns 1.
 * - Inputs: none. Output: returns 1.
 * - Globals: g_007a0948, g_00a86160. Callee: fn_45cad0. Callback: fn_4707f0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_007a0948;
extern char g_00a86160[];
extern void fn_4707f0(void);
extern void __fastcall fn_45cad0(void *ecx, void *edx);

int __fastcall t_4707d0(void)
{
    g_007a0948 = 0;
    fn_45cad0(g_00a86160, (void *)fn_4707f0);
    return 1;
}
