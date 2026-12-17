/*
 * probes/r_463f50/cand.c -- Clean C reconstruction of 0x00463f50 span (80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00463f50..0x00463fa0 (TU 28, 69 B code / 80 B span).
 * - Semantics:
 *   t_463f50: Calls fn_4794d0(); if g_005e8edc != 1 calls fn_462240();
 *             then calls fn_466210(&g_005e96e8) and returns 1.
 *   t_463f80: Calls fn_466360(&g_005e96e8, 1) and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /Gy- /c) under wibo 1.2.0.
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

extern int g_005e8edc;
extern unsigned char g_005e96e8;

extern void __fastcall fn_4794d0(void);
extern void __fastcall fn_462240(void);
extern void __fastcall fn_466210(void *p);
extern void __fastcall fn_466360(void *p, int arg);

int __fastcall t_463f50(void)
{
    fn_4794d0();
    if (g_005e8edc != 1) {
        fn_462240();
    }
    fn_466210(&g_005e96e8);
    return 1;
}

int __fastcall t_463f80(void)
{
    fn_466360(&g_005e96e8, 1);
    return 1;
}
