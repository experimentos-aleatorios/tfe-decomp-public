/*
 * probes/r_41b270/READABLE.c -- Clean C reconstruction of 0x0041b270 (42 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b270..0x0041b29e (TU 11, GAME).
 * - Semantics: Formats a string "bu%.2x:%s" (0x004b335c) into a 128-byte stack buffer
 *   using an int value and a string pointer (fastcall ecx= value? edx=str), then passes
 *   the buffer to fn_458320 (0x00458320) which consumes it.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern const char g_004b335c[];
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);
extern void __fastcall fn_458320(char *s);

void __fastcall t_41b270(int value, const char *str)
{
    char buf[128];
    fn_49c8f0(buf, g_004b335c, value, str);
    fn_458320(buf);
}
