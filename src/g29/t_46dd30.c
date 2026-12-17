/*
 * probes/r_46dd30/READABLE.c -- Clean C reconstruction of 0x0046dd30 (39 B + 9 B align = 48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046dd30..0x0046dd60 (TU 29, GAME).
 * - Semantics: Passes a global short to fn_45b0e0, calls fn_46da10, passes
 *   a global dword to fn_45ee00, then clears that global to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern short g_00a84298;
extern int g_00a8448c;

extern void __fastcall fn_45b0e0(int val);
extern void __fastcall fn_46da10(void);
extern void __fastcall fn_45ee00(int val);

void __fastcall t_46dd30(void)
{
    fn_45b0e0(g_00a84298);
    fn_46da10();
    fn_45ee00(g_00a8448c);
    g_00a8448c = 0;
}
