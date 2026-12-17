/*
 * probes/r_473100/READABLE.c -- Clean C reconstruction of 0x00473100 (17 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00473100..0x00473120 (TU 31, 17 B code + 15 B NOP padding).
 * - Semantics: Calls fn_45ec00(0x300) and increments global counter g_00a8672c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_45ec00(int arg);
extern int g_00a8672c;

void __fastcall t_473100(void)
{
    fn_45ec00(0x300);
    g_00a8672c++;
}
