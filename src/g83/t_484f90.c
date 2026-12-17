/*
 * probes/r_484f90/READABLE.c -- Clean C reconstruction of 0x00484f90 (t_484f90)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484f90..0x00484fe3 (83 B code / 96 B span).
 * - TU 83, GAME. Single caller.
 * - Semantics: __fastcall method-like init on object `p` (this in ECX).
 *   Calls fn_484ff0 four times, passing (ctx=p, dst field, string A, string B):
 *     fn_484ff0(p, (char*)p + 0x50, g_004aa860, g_004aa878);
 *     fn_484ff0(p, (char*)p + 0x60, g_004aa8b0, g_004aa8c8);
 *     fn_484ff0(p, (char*)p + 0x54, g_004aa888, g_004aa8a0);
 *     fn_484ff0(p, (char*)p + 0x64, g_004aa970, g_004aa988);
 *   fn_484ff0 is __fastcall (callee 0x00484ff0); strings are external data refs.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (96/96 span, 0 differing), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

#include <stddef.h>

extern void __fastcall fn_484ff0(void *ctx, void *dst, const char *a, const char *b);

extern const char g_004aa860[];
extern const char g_004aa878[];
extern const char g_004aa888[];
extern const char g_004aa8a0[];
extern const char g_004aa8b0[];
extern const char g_004aa8c8[];
extern const char g_004aa970[];
extern const char g_004aa988[];

void __fastcall t_484f90(void *p)
{
    fn_484ff0(p, (unsigned char *)p + 0x50, g_004aa860, g_004aa878);
    fn_484ff0(p, (unsigned char *)p + 0x60, g_004aa8b0, g_004aa8c8);
    fn_484ff0(p, (unsigned char *)p + 0x54, g_004aa888, g_004aa8a0);
    fn_484ff0(p, (unsigned char *)p + 0x64, g_004aa970, g_004aa988);
}
