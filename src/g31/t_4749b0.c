/*
 * probes/r_4749b0/READABLE.c -- Clean C reconstruction of 0x004749b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004749b0..0x004749da (42 B code, 48 B span, TU 31).
 * - Semantics: If global g_007a0c18 differs from first arg (ecx), calls
 *   fn_473880(ecx). Then calls fn_473500(saved edx, stack arg1, stack arg2)
 *   and returns its result masked to the low byte.
 * - Calling convention: __fastcall (ecx=a, edx=b, stack: c, d).
 * - Globals: g_007a0c18 (VA 0x007a0c18).
 * - Callees: fn_473880 (0x00473880), fn_473500 (0x00473500).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (48/48 B, 0 differing), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

extern int g_007a0c18;
extern void __fastcall fn_473880(int a);
extern int __fastcall fn_473500(int a, int b, int c);

int __fastcall t_4749b0(int a, int b, int c, int d)
{
    if (g_007a0c18 != a) {
        fn_473880(a);
    }
    return fn_473500(b, c, d) & 0xFF;
}
