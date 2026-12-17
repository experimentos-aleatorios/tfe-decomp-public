#include <string.h>

/*
 * probes/r_414ab0/READABLE.c -- Clean C reconstruction of 0x00414ab0 (17 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414ab0..0x00414ad0 (TU 11, GAME).
 * - Semantics: Zeroes 0x2272 dwords (0x89c8 bytes) at 0x00a605e0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 17/17 B code, 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern char g_00a605e0[0x89c8];

void __fastcall t_414ab0(void)
{
    memset(g_00a605e0, 0, sizeof(g_00a605e0));
}
