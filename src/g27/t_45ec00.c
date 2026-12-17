/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ec00 (13 B code, 16 B span)
 * - Semantics: tail-call wrapper; loads g_004b6ae0 as first arg and forwards
 *   original ecx as second arg to fn_45ec10.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_004b6ae0;
extern void __fastcall fn_45ec10(int a, int b);

void __fastcall t_45ec00(int a1)
{
    fn_45ec10(g_004b6ae0, a1);
}
