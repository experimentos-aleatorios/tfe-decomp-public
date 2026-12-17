/*
 * probes/r_457a60/READABLE.c
 *
 * MATCHED: 0x00457a60..0x00457ae0 (123 B code / 128 B span, TU g26)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 5/5 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Sections: `.text` only (no `.rdata`/`.data`/`.bss`).
 * - Headers: `<windows.h>`, `<mmsystem.h>` (`auxSetVolume` IAT `0x004aa250`).
 * - Semantics: Sets WinMM aux volume on device `g_005349f8` according to mode `g_005349fc`:
 *   early-out if `device == 0` or `mode == 4`; mode 1 packs `(right << 16) | left` (WinMM
 *   low-word = left, high-word = right); mode 2 averages `(left + right) / 2`.
 * - Breakthrough: Fixing the inverted stereo channel packing to `((unsigned int)right << 16) | left`
 *   (and `((int)left + (int)right) / 2`) while removing the 5 spurious C89 headers aligned both
 *   parameter spill slots `[esp+0x4]`/`[esp+0xc]` (`d=2 -> 0`).
 */

#include <windows.h>
#include <mmsystem.h>

extern unsigned int g_005349f8;
extern unsigned char g_005349fc;

void __fastcall t_457a60(unsigned short left, unsigned short right)
{
    if (g_005349f8 == 0) return;
    if (g_005349fc == 4) return;

    if (g_005349fc == 1) {
        auxSetVolume(g_005349f8, ((unsigned int)right << 16) | (unsigned int)left);
    }
    if (g_005349fc == 2) {
        auxSetVolume(g_005349f8, (unsigned int)(((int)left + (int)right) / 2));
    }
}
