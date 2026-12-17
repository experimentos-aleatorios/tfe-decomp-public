/*
 * probes/r_463ea0/READABLE.c -- Clean C reconstruction of 0x00463ea0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00463ea0 (52 B code / 64 B span, TU 28, GAME).
 * - Semantics: Dispatches by g_005e8edc: if != 1 calls fn_462200(), else
 *   calls fn_4615e0(). Then calls fn_466280(&g_005e96e8) and
 *   fn_4661b0(&g_005e96e8, 1), returning 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_005e8edc;
extern unsigned char g_005e96e8[];

extern void __fastcall fn_4615e0(void);
extern void __fastcall fn_462200(void);
extern void __fastcall fn_466280(void *obj);
extern void __fastcall fn_4661b0(void *obj, int arg);

int __fastcall t_463ea0(void)
{
    if (g_005e8edc != 1)
        fn_462200();
    else
        fn_4615e0();

    fn_466280(g_005e96e8);
    fn_4661b0(g_005e96e8, 1);
    return 1;
}
