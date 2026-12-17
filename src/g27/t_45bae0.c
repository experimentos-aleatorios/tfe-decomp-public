/*
 * probes/r_45bae0/READABLE.c -- Clean C reconstruction of 0x0045bae0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045bae0..0x0045bb09 (41 B code / 48 B span, TU 27, GAME).
 * - Semantics: Copies the global null-terminated string at 0x00a864b0 into dst,
 *   including the terminating NUL (strlen+1 bytes), using dword then byte moves.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

#include <string.h>

extern char g_00a864b0[];

void __fastcall t_45bae0(char *dst)
{
    strcpy(dst, g_00a864b0);
}
