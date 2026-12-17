/*
 * probes/r_471cd0/cand.c -- Clean C reconstruction of 0x00471cd0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471cd0..0x00471d45 (117 B code)
 * - Semantics: Initializes 5 joystick device slots at 0x00a824e0 (stride 0x198).
 *   Clears 0x1FE dwords across all slots, sets up JOYINFOEX on stack
 *   (dwSize=0x34, dwFlags=0xC83), then for each slot calls joyGetPosEx;
 *   on success sets present flag at +0x194, calls joyConfigChanged(0),
 *   and calls joyGetDevCapsA(id, caps=slot, 0x194).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <windows.h>
#include <mmsystem.h>
#pragma intrinsic(memset)

__declspec(dllimport) MMRESULT __stdcall joyGetPosEx(UINT uJoyID, LPJOYINFOEX pji);
__declspec(dllimport) MMRESULT __stdcall joyConfigChanged(DWORD dwFlags);
__declspec(dllimport) MMRESULT __stdcall joyGetDevCapsA(UINT uJoyID, LPJOYCAPS pjc, UINT cbjc);

extern char g_00a824e0[];
extern char g_00a82cd8[];

void __fastcall t_471cd0(void)
{
    JOYINFOEX ji;
    int i;
    char *slot;
    MMRESULT (__stdcall *pJoyConfigChanged)(DWORD);
    MMRESULT (__stdcall *pJoyGetDevCapsA)(UINT, LPJOYCAPS, UINT);

    pJoyConfigChanged = joyConfigChanged;
    pJoyGetDevCapsA = joyGetDevCapsA;

    memset(g_00a824e0, 0, 0x1FE * 4);

    ji.dwSize = 0x34;
    ji.dwFlags = 0xC83;

    i = 0;
    slot = g_00a824e0;
    do {
        if (joyGetPosEx((UINT)i, &ji) == 0) {
            *(DWORD *)(slot + 0x194) = 1;
            pJoyConfigChanged(0);
            pJoyGetDevCapsA((UINT)i, (LPJOYCAPS)slot, 0x194);
        }
        slot += 0x198;
        i++;
    } while ((int)slot < (int)g_00a82cd8);
}