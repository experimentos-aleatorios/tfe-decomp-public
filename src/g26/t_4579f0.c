/*
 * probes/r_4579f0/READABLE.c -- Clean C reconstruction of 0x004579f0 (104 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004579f0..0x00457a58 (TU 26, GAME).
 * - Semantics: Iterates audio devices via WINMM auxGetNumDevs/auxGetDevCapsA.
 *   For each device with wTechnology == AUXCAPS_CDAUDIO (1), sets global
 *   g_005349fc based on dwSupport: 1 if AUXCAPS_VOLUME (0x02), else 2 if
 *   AUXCAPS_LRVOLUME (0x01), else 4; stores device index in g_005349f8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 104/104 B code, 0 differing, lawcheck CLEAN, PLANT OK.
 */

#include <windows.h>
#include <mmsystem.h>

extern unsigned char g_005349fc;
extern int g_005349f8;

void __fastcall t_4579f0(void)
{
    AUXCAPS caps;
    UINT i;

    for (i = 0; i < auxGetNumDevs(); i++) {
        auxGetDevCapsA(i, &caps, sizeof(caps));
        if (caps.wTechnology == 1) {
            unsigned char al = (unsigned char)caps.dwSupport;
            if (al & 2) {
                g_005349fc = 1;
            } else {
                g_005349fc = 2;
                if ((al & 1) == 0) {
                    g_005349fc = 4;
                }
            }
            g_005349f8 = i;
        }
    }
}
