/*
 * probes/r_46c240/READABLE.c -- Clean C reconstruction of 0x0046c240 (28 B + 4 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c240..0x0046c260 (TU 28).
 * - Semantics: If global g_00a86740 is NULL, return 0. Otherwise, if the
 *   fastcall parameter is 8, call fn_46c120(); then return 1.
 * - Inputs: ecx = param (fastcall).
 * - Outputs: eax = 0 if g_00a86740 is NULL, else 1.
 * - Globals: g_00a86740 (int, read-only check).
 * - Callees: fn_46c120 (fastcall, called only when param == 8).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a86740;
extern void __fastcall fn_46c120(void);

int __fastcall t_46c240(int param)
{
    if (g_00a86740 == 0) {
        return 0;
    }
    if (param == 8) {
        fn_46c120();
    }
    return 1;
}
