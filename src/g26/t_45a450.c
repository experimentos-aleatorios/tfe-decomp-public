/*
 * probes/r_45a450/READABLE.c -- Clean C reconstruction of 0x0045a450 (39 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a450..0x0045a480 (TU 26).
 * - Semantics: Copies a NUL-terminated string from src into the global buffer
 *   at 0x00546948, including the terminator.
 * - Globals: g_00546948[] is the destination string buffer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

#include <string.h>

extern char g_00546948[];

void __fastcall t_45a450(char *src)
{
    strcpy(g_00546948, src);
}
