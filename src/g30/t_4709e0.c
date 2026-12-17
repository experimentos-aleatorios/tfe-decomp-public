/*
 * probes/r_4709e0/READABLE.c -- Clean C reconstruction of 0x004709e0 (24 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004709e0..0x00470a00 (TU 30, GAME).
 * - Semantics: Calls fn_45d840 with global g_007a09bc, clears the global, returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 24/24 B code, 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern int g_007a09bc;
extern void __fastcall fn_45d840(int arg);

int __fastcall t_4709e0(void)
{
    fn_45d840(g_007a09bc);
    g_007a09bc = 0;
    return 0;
}
