/*
 * probes/r_464770/cand.c -- Clean C reconstruction of 0x00464770
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464770..0x00464790 (TU 28, 29 B code + 3 B NOP pad).
 * - Semantics: Formats two strings via fn_45b2b0(0, "%s %s", a, fn_4794e0(b)).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern const char g_004b7820[];
extern const char *__fastcall fn_4794e0(const char *s);
extern void __cdecl fn_45b2b0(int dst, const char *fmt, const char *a, const char *b);

void __fastcall t_464770(const char *a, const char *b)
{
    fn_45b2b0(0, g_004b7820, a, fn_4794e0(b));
}
