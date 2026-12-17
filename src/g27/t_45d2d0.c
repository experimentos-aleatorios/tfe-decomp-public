/*
 * probes/r_45d2d0/cand.c -- Clean C reconstruction of 0x0045d2d0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045d2d0..0x0045d3f5 (TU 27, GAME).
 * - Semantics: Registers the "Libsys2" window class, creates and shows the main
 *   window, then caches the window handle, its DC, the screen metrics, the
 *   vertical device cap and the "LIBSYS" broadcast message id in globals.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <windows.h>

extern void __fastcall fn_46f8a0(char *p);
extern LRESULT CALLBACK fn_45cd90(HWND, UINT, WPARAM, LPARAM);

extern HINSTANCE g_00a86128;
extern HWND      g_00a86130;
extern HDC       g_00a8612c;
extern int       g_00a86134;
extern int       g_00a86138;
extern int       g_00a8613c;
extern int       g_00a866c4;
extern int       g_00a86004;
extern UINT      g_00a86000;
extern char      g_00a86020[];

extern const char g_004b6a48[];
extern const char g_004b6a50[];
extern const char g_004b6a58[];

/* GetDeviceCaps() index for the horizontal resolution. The MSVC 5.0 SDK header
   still carries the Windows 3.x value (88) for LOGPIXELSX, so the modern
   Win95 value used by the original code is spelled out here. */
enum { DEV_CAP_LOGPIXELSX = 12 };

int __fastcall t_45d2d0(HINSTANCE hInstance, int nCmdShow)
{
    WNDCLASSA wc;
    HWND hwnd;
    int (__stdcall *pGetSystemMetrics)(int);

    memset(&wc, 0, sizeof(wc));
    wc.style = 3;
    wc.lpfnWndProc = fn_45cd90;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconA(hInstance, g_004b6a58);
    wc.hCursor = LoadCursorA(NULL, (LPCSTR)0x7f00);
    wc.hbrBackground = NULL;
    wc.lpszMenuName = NULL;
    wc.lpszClassName = g_004b6a50;

    RegisterClassA(&wc);

    g_00a86128 = hInstance;
    fn_46f8a0(g_00a86020);

    hwnd = CreateWindowExA(0x00040000L, g_004b6a50, g_00a86020, 0x80080000L,
                           0, 0, 0, 0, NULL, NULL, hInstance, NULL);
    if (hwnd == NULL) {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    g_00a86130 = hwnd;

    g_00a8612c = GetDC(hwnd);
    pGetSystemMetrics = GetSystemMetrics;
    g_00a86134 = pGetSystemMetrics(SM_CXSCREEN);
    g_00a86138 = pGetSystemMetrics(SM_CYSCREEN);
    g_00a8613c = GetDeviceCaps(g_00a8612c, DEV_CAP_LOGPIXELSX);
    g_00a866c4 = 0;
    g_00a86004 = 0;
    g_00a86000 = RegisterWindowMessageA(g_004b6a48);

    return 1;
}
