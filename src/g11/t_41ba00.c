/*
 * probes/r_41ba00/cand.c -- Clean C reconstruction of 0x0041ba00
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041ba00..0x0041ba21 (33 B code, 48 B span, TU 11).
 * - Semantics: saves ecx (this) in esi, calls fn_458300(), then calls
 *   fn_458280(2, &g_00a5c228, 0) after storing ecx into g_00a5c228.
 * - Signature: __fastcall void(int ecx) based on ecx usage and call conv.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a5c228;

extern void __fastcall fn_458300(void);
extern void __fastcall fn_458280(int ecx, void *edx, int arg0);

void __fastcall t_41ba00(int ecx)
{
    int saved = ecx;
    fn_458300();
    g_00a5c228 = saved;
    fn_458280(2, &g_00a5c228, 0);
}
