/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a240..0x0045a250 (10 B code, 16 B span)
 * - Semantics: Tail-calls fn_454af0 with &g_004c6918 in ECX.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void *g_004c6918;
extern void __fastcall fn_454af0(void *p);

void __fastcall t_45a240(void)
{
    fn_454af0(&g_004c6918);
}
