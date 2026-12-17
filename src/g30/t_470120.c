/*
 * probes/r_470120/READABLE.c -- Clean C reconstruction of 0x00470120 (51 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470120..0x00470153 (TU 30).
 * - Semantics: If global flag g_007a083c is nonzero, calls four cleanup/update
 *   functions (fn_462200, fn_46fc30 with g_007a0844 in ECX, fn_47e1b0, fn_47e0f0),
 *   clears g_007a083c, then returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), verify --plant PLANT OK, lawcheck --strict-code CLEAN.
 */

extern int g_007a083c;
extern int g_007a0844;

extern void __fastcall fn_462200(void);
extern void __fastcall fn_46fc30(int arg);
extern void __fastcall fn_47e1b0(void);
extern void __fastcall fn_47e0f0(void);

int __fastcall t_470120(void)
{
    if (g_007a083c) {
        fn_462200();
        fn_46fc30(g_007a0844);
        fn_47e1b0();
        fn_47e0f0();
        g_007a083c = 0;
    }
    return 1;
}
