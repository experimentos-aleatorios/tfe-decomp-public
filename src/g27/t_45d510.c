/*
 * probes/r_45d510/cand.c -- Clean C reconstruction of 0x0045d510
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045d510..0x0045d620 (267 B code / 272 B span, TU 27).
 * - Semantics: Window style/size toggle. msg==0x100: set borderless style,
 *   compute centered rect from GetSystemMetrics + saved screen size, SetWindowPos,
 *   show cursor until visible. Else: restore windowed style/size, hide cursor until
 *   hidden. Calls fn_46c6b0 and returns 1.
 * - Globals: g_00a86130 (HWND), g_00a86134/g_00a86138 (saved width/height).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <stdlib.h>

typedef struct HWND__ { int unused; } *HWND;

extern HWND g_00a86130;
extern int g_00a86134;
extern int g_00a86138;

__declspec(dllimport) int __stdcall ShowCursor(int bShow);
__declspec(dllimport) int __stdcall GetSystemMetrics(int nIndex);
__declspec(dllimport) int __stdcall SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, unsigned int uFlags);
__declspec(dllimport) long __stdcall SetWindowLongA(HWND hWnd, int nIndex, long dwNewLong);

extern void __fastcall fn_46c6b0(void);

int __fastcall t_45d510(int w, int h, unsigned int msg)
{
    int ww;
    int hh;

    ww = w;
    hh = h;
    if (msg == 0x100) {
        int frameW;
        int frameH;
        int x;
        int y;

        SetWindowLongA(g_00a86130, -16, 0x10C80000);

        frameW = GetSystemMetrics(32) + ww;
        frameW += GetSystemMetrics(5) * 2;
        frameH = GetSystemMetrics(33) + hh;
        frameH += GetSystemMetrics(6) * 2;
        frameH += GetSystemMetrics(4);

        x = (g_00a86134 - ww) / 2;
        if (x < 0)
            x = 0;
        y = (g_00a86138 - hh) / 2;
        if (y < 0)
            y = 0;

        SetWindowPos(g_00a86130, (HWND)0, x, y, frameW, frameH, 4);

        while (ShowCursor(1) < 0)
            ;
    } else {
        SetWindowLongA(g_00a86130, -16, (long)0x90080000);
        SetWindowPos(g_00a86130, (HWND)0, 0, 0, ww, hh, 4);

        while (ShowCursor(0) >= 0)
            ;
    }

    fn_46c6b0();
    return 1;
}
