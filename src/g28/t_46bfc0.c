/*
 * PORT NOTES (r_46bfc0, 0x0046bfc0):
 * - Target: PC.EXE VA 0x0046bfc0..0x0046c120 (TU 28)
 * - Semantics: Plays CD audio track `track` for `count` iterations.
 *   Queries track length/position via mciSendStringA, issues play command,
 *   sets globals, and arms SetTimer if remaining count != 0.
 * - BREAKTHROUGH: use `count - 1` as a temp (not in-place on param) to get
 *   `lea eax,[ebp-1]; mov g_79eed0,edi; test eax,eax; mov g_79eecc,eax`
 *   instead of `dec ebp; ...; mov g_79eecc,ebp`.
 * - Globals: g_00a86740, g_00a86130, g_0079eed0, g_0079eecc, g_0079eed8.
 * - Callees: KillTimer, mciSendStringA, SetTimer, fn_49c8f0 (sprintf),
 *   fn_49daa0 (atol), fn_46bf90 (timer proc).
 */

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

extern int g_00a86740;
extern HWND g_00a86130;
extern int g_0079eed0;
extern int g_0079eecc;
extern int g_0079eed8;

extern int __cdecl fn_49c8f0(char *dst, const char *fmt, ...);
extern int __cdecl fn_49daa0(const char *s);

extern void __stdcall fn_46bf90(HWND, UINT, UINT, DWORD);

extern const char g_004b81f4[];
extern const char g_004b8214[];
extern const char g_004b8238[];

int __fastcall t_46bfc0(int track, int count)
{
    char cmd[256];
    char resp[256];
    int track_len;
    int track_pos;
    int remaining;
    int status;

    if (g_00a86740 == 0) {
        return 0;
    }

    KillTimer(g_00a86130, 0xFADA0u);

    fn_49c8f0(cmd, g_004b8238, track);
    status = mciSendStringA(cmd, resp, 0xFFu, g_00a86130);
    if (status != 0) {
        return 0;
    }
    track_len = fn_49daa0(resp);

    fn_49c8f0(cmd, g_004b8214, track);
    status = mciSendStringA(cmd, resp, 0xFFu, g_00a86130);
    if (status != 0) {
        return 0;
    }
    track_pos = fn_49daa0(resp);

    fn_49c8f0(cmd, g_004b81f4, track_pos, track_pos + track_len);
    status = mciSendStringA(cmd, 0, 0, g_00a86130);
    if (status != 0) {
        return 0;
    }

    g_0079eed0 = track;
    remaining = count - 1;
    g_0079eecc = remaining;
    if (remaining != 0) {
        SetTimer(g_00a86130, 0xFADA0u, (UINT)track_len, fn_46bf90);
    }

    g_0079eed8 = 1;
    return 1;
}
