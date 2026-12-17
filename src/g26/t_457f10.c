/*
 * probes/r_457f10/READABLE.c -- Clean C reconstruction of 0x00457f10 (21 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457f10..0x00457f25 (TU 26, GAME).
 * - Semantics: Calls helper fn_457de0(), clears global g_005349ec to 0,
 *   returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern void __fastcall fn_457de0(void);
extern int g_005349ec;

int __fastcall t_457f10(void)
{
    fn_457de0();
    g_005349ec = 0;
    return 1;
}
