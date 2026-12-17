/*
 * probes/r_46c170/READABLE.c -- Clean C reconstruction of 0x0046c170 (74 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c170..0x0046c1c0 (TU 28, GAME).
 * - Semantics: Pauses CD audio if audio is active and CD is playing.
 *   Checks g_00a86740 and g_0079eed8; if either is zero returns 0.
 *   Sends "pause cdaudio" via mciSendStringA, kills timer 0xFADA0 on
 *   window g_00a86130 via KillTimer, sets g_0079eed4 = 1, returns 1.
 * - Globals: g_00a86740, g_0079eed8 (guards), g_00a86130 (HWND),
 *   g_0079eed4 (paused flag).
 * - Imports: WINMM.dll!mciSendStringA, USER32.dll!KillTimer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (80/80 B, 0 differing), lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef void *HWND;
typedef char *LPSTR;
typedef const char *LPCSTR;
typedef unsigned int UINT_PTR;
typedef int BOOL;
typedef DWORD MCIERROR;

extern int g_00a86740;
extern int g_0079eed8;
extern HWND g_00a86130;
extern int g_0079eed4;

extern const char g_004b8268[]; /* "pause cdaudio" */

__declspec(dllimport) MCIERROR __stdcall mciSendStringA(LPCSTR lpstrCommand,
                                                        LPSTR lpstrReturnString,
                                                        UINT uReturnLength,
                                                        HWND hwndCallback);
__declspec(dllimport) BOOL __stdcall KillTimer(HWND hWnd, UINT_PTR uIDEvent);

int __fastcall t_46c170(void)
{
    if (g_00a86740 == 0)
        return 0;
    if (g_0079eed8 == 0)
        return 0;

    mciSendStringA(g_004b8268, 0, 0, g_00a86130);
    KillTimer(g_00a86130, 0xFADA0u);
    g_0079eed4 = 1;
    return 1;
}
