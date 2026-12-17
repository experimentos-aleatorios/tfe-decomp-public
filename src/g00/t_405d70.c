/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00405d70 (31 B, TU 0, GAME)
 * - Semantics: Calls fn_458320(0x1f8003fc), stores result in g_00a6adc0,
 *   calls fn_4055e0(), then tail-calls fn_458320(g_00a6adc0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a6adc0;
extern int __fastcall fn_458320(int arg);
extern void __fastcall fn_4055e0(void);

void __fastcall t_405d70(void)
{
    g_00a6adc0 = fn_458320(0x1f8003fc);
    fn_4055e0();
    fn_458320(g_00a6adc0);
}
