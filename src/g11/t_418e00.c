#include <string.h>

/*
 * probes/r_418e00/READABLE.c -- Clean C reconstruction of 0x00418e00 (17 B + 15 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00418e00..0x00418e20 (TU 11, leaf).
 * - Semantics: Zero-fills 0xB86 dwords (0x2E18 bytes) at global 0x00a5c840.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern unsigned char g_00a5c840[0x2E18];

void __fastcall t_418e00(void)
{
    memset(g_00a5c840, 0, sizeof(g_00a5c840));
}
