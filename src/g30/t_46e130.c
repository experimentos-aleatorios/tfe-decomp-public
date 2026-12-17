/*
 * probes/r_46e130/READABLE.c -- Clean C reconstruction of PC.EXE 0x0046e130 (648 B code / 656 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e130..0x0046e3c0 (648 B code / 656 B span, TU 30 / GAME, LIBSYS).
 * - Semantics: Movie/audio streaming producer thread companion to t_46df00.
 *     * Resets frame counter g_00a841d4, runs fn_46c6b0(), reads 16-bit frame count (g_00a842a8)
 *       and frame rate (g_00a8424c) from file handle g_00a84298 via fn_45b140.
 *     * Computes audio ring slot count ((rate * 20) / 15), per-frame audio byte count
 *       g_00a842a4 = (g_00a844a0.field_00 * g_00a844a0.field_14) / rate, and chunk size
 *       g_00a8429c = g_00a842a4 + 2.
 *     * Loops over all frames: waits on producer semaphore g_00a84470 (polling Sleep(0) on
 *       WAIT_TIMEOUT until g_00a84140 is set), reads audio chunk into g_00a84238, locks audio
 *       buffer via fn_47daa0, invokes decode callback g_00a842ac, unlocks via fn_47dae0, reads
 *       4-byte video frame size g_00a841d0, records total size in g_00a83d00[idx], selects
 *       destination buffer (g_00a84148 for frame 0, else g_00a841e0[idx]) into g_00a84180[idx],
 *       reads video frame bytes, advances 20-entry video ring and audio ring, increments
 *       g_00a841d4, and signals consumer semaphore g_00a842c0.
 *     * After the frame loop, while neither stop flag (g_00a84140 / g_00a84294) is set, waits on
 *       g_00a84470, zeroes the audio buffer slice with memset, advances idx, and releases
 *       g_00a842c0; finally sets completion flag g_00a84230 = 1.
 * - Platform/HAL glue: Win32 WaitForSingleObject, Sleep, ReleaseSemaphore; DirectSound lock/unlock
 *   helpers fn_47daa0 / fn_47dae0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>
#pragma intrinsic(memset)

typedef struct SoundObj {
    unsigned int field_00;
    unsigned int field_04;
    unsigned int field_08;
    unsigned int field_0c;
    unsigned int field_10;
    unsigned int field_14;
} SoundObj;

__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *hHandle, unsigned long dwMilliseconds);
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
__declspec(dllimport) int __stdcall ReleaseSemaphore(void *hSemaphore, long lReleaseCount, long *lpPreviousCount);

extern short g_00a83d00[];
extern int g_00a84140;
extern void *g_00a84148;
extern void *g_00a84180[];
extern unsigned int g_00a841d0;
extern int g_00a841d4;
extern void *g_00a841e0[20];
extern int g_00a84230;
extern void *g_00a84238;
extern unsigned short g_00a8424c;
extern int g_00a84294;
extern short g_00a84298;
extern unsigned int g_00a8429c;
extern void *g_00a842a0;
extern unsigned int g_00a842a4;
extern unsigned short g_00a842a8;
extern void (__cdecl *g_00a842ac)(void *);
extern void *g_00a842c0;
extern void *g_00a84470;
extern SoundObj g_00a844a0;
extern int g_00a8673c;

extern void __fastcall fn_45b140(int fd, void *buf, unsigned int size);
extern void __fastcall fn_46c6b0(void);
extern void *__fastcall fn_47daa0(int offset, int size);
extern void __fastcall fn_47dae0(void);

void __fastcall t_46e130(void)
{
    int i;
    int idx;
    int audioIdx;
    int audioSlots;
    unsigned int rate;
    unsigned long r;

    idx = 0;
    g_00a841d4 = 0;
    fn_46c6b0();

    fn_45b140(g_00a84298, &g_00a842a8, 2);
    fn_45b140(g_00a84298, &g_00a8424c, 2);

    rate = g_00a8424c;
    audioIdx = 0;
    audioSlots = (int)((rate * 20U) / 15U);
    g_00a842a4 = (g_00a844a0.field_00 * g_00a844a0.field_14) / rate;
    g_00a8429c = g_00a842a4 + 2;

    for (i = 0; i < (int)g_00a842a8; i++) {
        while ((r = WaitForSingleObject(g_00a84470, 0x640)) == 0x102) {
            if (g_00a84140 != 0) {
                break;
            }
            Sleep(0);
        }

        if (g_00a84140 != 0 || g_00a84294 != 0) {
            break;
        }

        fn_45b140(g_00a84298, g_00a84238, g_00a8429c);

        if (g_00a8673c != 0) {
            g_00a842a0 = fn_47daa0(audioIdx * g_00a842a4 * 2, g_00a842a4 * 2);
            g_00a842ac(g_00a842a0);
            fn_47dae0();
        }

        fn_45b140(g_00a84298, &g_00a841d0, 4);
        g_00a83d00[idx] = (short)(g_00a8429c + g_00a841d0);

        g_00a84180[idx] = (i != 0) ? g_00a841e0[idx] : g_00a84148;
        fn_45b140(g_00a84298, g_00a84180[idx], g_00a841d0);

        idx++;
        if (idx >= 20) {
            idx = 0;
        }

        audioIdx++;
        if (audioIdx >= audioSlots) {
            audioIdx = 0;
        }

        g_00a841d4++;
        ReleaseSemaphore(g_00a842c0, 1, 0);
    }

    while (g_00a84140 == 0 && g_00a84294 == 0) {
        if (WaitForSingleObject(g_00a84470, 0x640) == 0x102) {
            if (g_00a84140 != 0) {
                break;
            }
        }

        if (g_00a8673c != 0) {
            g_00a842a0 = fn_47daa0(audioIdx * g_00a842a4 * 2, g_00a842a4 * 2);
            memset(g_00a842a0, 0, g_00a842a4 * 2);
            fn_47dae0();
        }

        idx++;
        if (idx >= 20) {
            idx = 0;
        }

        ReleaseSemaphore(g_00a842c0, 1, 0);
    }

    g_00a84230 = 1;
}
