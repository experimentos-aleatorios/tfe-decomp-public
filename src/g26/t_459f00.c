/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459f00..0x00459f19 (25 B, TU 26, GAME)
 * - Semantics: Thin __fastcall wrapper forwarding (a1..a4, 2 stack args) to
 *   fn_464490 with global self g_005ea388 in ECX. Passes a2 in both EDX and
 *   as the second stack arg (matches target exactly).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_464490(char *self, int a2, int a3, int a4, int a5, int a6);
extern char g_005ea388[];

void __fastcall t_459f00(int a1, int a2, int a3, int a4)
{
    fn_464490(g_005ea388, a2, a1, a2, a3, a4);
}
