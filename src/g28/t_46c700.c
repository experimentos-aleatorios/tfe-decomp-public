/*
 * probes/r_46c700/READABLE.c -- Clean C reconstruction of 0x0046c700 (31 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c700..0x0046c71f (TU 28, 31 B code + 1 B nop = 32 B span).
 * - Semantics: Caches globals g_00a86130 and g_00a86128 in callee-saved regs,
 *   calls fn_46c780() (no args), then calls fn_46c7c0(g_00a86130, g_00a86128)
 *   with ecx=g_00a86130, edx=g_00a86128 (__fastcall).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void *g_00a86128;
extern void *g_00a86130;
extern void __fastcall fn_46c780(void);
extern void __fastcall fn_46c7c0(void *a, void *b);

void __fastcall t_46c700(void)
{
    void *a;
    void *b;

    a = g_00a86130;
    b = g_00a86128;
    fn_46c780();
    fn_46c7c0(a, b);
}
