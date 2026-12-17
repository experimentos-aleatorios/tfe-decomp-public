/*
 * src/g11/t_41b220.c -- Clean C reconstruction of 0x0041b220 (48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b220..0x0041b250 (TU 11, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern const char g_004b3354[];
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);
extern void __fastcall fn_458340(char *s);

void __fastcall t_41b220(int value)
{
    char buf[16];
    fn_49c8f0(buf, g_004b3354, value);
    fn_458340(buf);
}
