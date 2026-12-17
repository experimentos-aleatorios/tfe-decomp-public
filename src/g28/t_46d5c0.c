/*
 * probes/r_46d5c0/READABLE.c -- Clean C reconstruction of 0x0046d5c0 (41 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d5c0..0x0046d5e9 (TU 28, GAME).
 * - Semantics: Iterates over g_00a842b8 entries in g_00a842e0[] and calls
 *   fn_45ee00 for each element. The callee is __fastcall and receives the
 *   element in ECX.
 * - Globals: g_00a842b8 (int count), g_00a842e0 (int array).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a842b8;
extern int g_00a842e0[];

extern void __fastcall fn_45ee00(int arg);

void __fastcall t_46d5c0(void)
{
    int i;

    for (i = 0; i < g_00a842b8; i++) {
        fn_45ee00(g_00a842e0[i]);
    }
}
