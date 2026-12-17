/*
 * probes/r_484080/READABLE.c
 *
 * MATCHED: 0x00484080..0x004840d0 (73 B code / 80 B span, TU g83)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 7/7 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Sections: `.text` only (no `.rdata`/`.data`/`.bss`).
 * - Semantics: If g_00a7fc28 is within [g_00a7fc38, g_00a7fc3c], copies
 *   (g_00a7fc34 - g_00a7fc30) bytes from src+g_00a7fc30 to g_00a7b418+g_00a7fc30.
 *   Always increments g_00a7fc28.
 * - Breakthrough: Computing `unsigned char *s = src + g_00a7fc30;` using the global directly
 *   makes `src` (`edx`) the SIB base (`lea esi, [edx+eax*1]`), while caching `int off = g_00a7fc30;`
 *   for `g_00a7b418 + off` keeps `off` (`eax`) as the SIB base (`lea edi, [eax+edx*1]`),
 *   resolving the 1-byte SIB diff at `+0x26` cleanly (`d=1 -> 0`).
 */

#include <string.h>
#pragma intrinsic(memcpy)

extern int g_00a7fc28;
extern int g_00a7fc30;
extern int g_00a7fc34;
extern int g_00a7fc38;
extern int g_00a7fc3c;
extern unsigned char *g_00a7b418;

void __fastcall t_484080(unsigned char *src)
{
    if (g_00a7fc28 >= g_00a7fc38 && g_00a7fc28 <= g_00a7fc3c) {
        unsigned char *s = src + g_00a7fc30;
        int off = g_00a7fc30;
        memcpy(g_00a7b418 + off, s, g_00a7fc34 - off);
    }
    g_00a7fc28++;
}
