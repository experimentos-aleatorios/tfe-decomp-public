/*
 * probes/r_459e50/READABLE.c -- Clean C reconstruction of 0x00459e50 (44 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459e50..0x00459e80 (TU 26, GAME).
 * - Semantics: __fastcall(const char *src in ECX). Copies src string including
 *   NUL terminator to global buffer g_004b5ea0 and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

#include <string.h>

extern char g_004b5ea0[];

int __fastcall t_459e50(const char *src)
{
    strcpy(g_004b5ea0, src);
    return 1;
}
