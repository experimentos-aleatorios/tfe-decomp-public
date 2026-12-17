/*
 * probes/r_468fa0/READABLE.c -- Clean C reconstruction of 0x00468fa0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00468fa0..0x00468fc0 (31 B code, 32 B span incl. nop pad).
 * - Semantics: clears global flag g_0069e370, calls fn_45cad0 with &g_00a86160 and
 *   function pointer fn_468fc0, then returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS 32/31 B span/code, differing=0, lawcheck --strict-code CLEAN.
 */

extern void *g_00a86160;
extern int g_0069e370;
extern void __fastcall fn_45cad0(void *a, void *b);
extern void fn_468fc0(void);

int __fastcall t_468fa0(void)
{
    g_0069e370 = 0;
    fn_45cad0(&g_00a86160, (void *)fn_468fc0);
    return 1;
}
