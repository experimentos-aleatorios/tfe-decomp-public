/*
 * probes/r_45cd90/READABLE.c -- Clean C reconstruction of 0x0045cd90
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045cd90..0x0045cfac (540 B code / 544 B span, TU 27, GAME).
 * - Semantics: Main window procedure (`WndProc`). Handles the registered
 *   custom broadcast message (`g_00a86000`), `WM_DESTROY`, `WM_PAINT`,
 *   `WM_CLOSE`, `WM_ACTIVATEAPP`, `WM_WINDOWPOSCHANGING`, `WM_NCHITTEST`
 *   (blocks `HTSYSMENU`), `WM_CHAR`, `WM_SYSCOMMAND` (blocks `SC_SCREENSAVE`,
 *   `SC_MONITORPOWER`, `SC_KEYMENU`), and `MM_MCINOTIFY` callbacks.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <windows.h>
#include <mmsystem.h>

typedef struct Obj45d840 {
    unsigned char pad0[0x0c];
    void *field_0c;
    unsigned int field_10;
} Obj45d840;

extern void __fastcall fn_45cc40(void);
extern void __fastcall fn_45cfb0(void);
extern void __fastcall fn_45cfe0(void);
extern void __fastcall fn_45d840(Obj45d840 *obj);
extern int __fastcall fn_46c240(int param);
extern void __fastcall fn_46c680(unsigned short value);
extern int __fastcall fn_46d2c0(int arg1, int arg2);
extern void __fastcall fn_46d300(void);

extern int g_004b69cc;
extern int g_00546b10;
extern void (__fastcall *g_00546b28)(LPARAM lParam);
extern Obj45d840 *g_00546b2c;
extern LPARAM g_0079eedc;
extern LPARAM g_007a0328;
extern UINT g_00a86000;
extern void (__fastcall *g_00a86004)(int active);
extern HWND g_00a86130;
extern int g_00a866c4;

LRESULT CALLBACK t_45cd90(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    if (Msg == g_00a86000 && hWnd == g_00a86130) {
        if (g_00546b28 != NULL) {
            g_00546b28(lParam);
        }
        return 1;
    }

    if (hWnd == g_00a86130) {
        switch (Msg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        case WM_PAINT:
            fn_45cc40();
            return 0;

        case WM_CLOSE:
            fn_46d300();
            g_00546b10 = 1;
            return 0;

        case WM_ACTIVATEAPP:
            if (g_004b69cc == (int)wParam) {
                return 0;
            }
            g_004b69cc = (int)wParam;
            InvalidateRgn(g_00a86130, NULL, FALSE);
            if (g_004b69cc != 0) {
                fn_45cfb0();
                if (g_00546b2c != NULL) {
                    fn_45d840(g_00546b2c);
                    g_00546b2c = NULL;
                }
            } else {
                fn_45cfe0();
            }
            if (g_00a86004 != NULL) {
                g_00a86004(g_004b69cc);
            }
            return 0;

        case WM_WINDOWPOSCHANGING:
            if (g_00a866c4 == 0) {
                WINDOWPOS *wp = (WINDOWPOS *)lParam;
                wp->x = 0;
                wp->y = 0;
            }
            break;

        case WM_NCHITTEST:
            {
                LRESULT ret = DefWindowProcA(hWnd, WM_NCHITTEST, wParam, lParam);
                return (ret == HTSYSMENU) ? HTNOWHERE : ret;
            }

        case WM_CHAR:
            fn_46c680((unsigned short)wParam);
            break;

        case WM_SYSCOMMAND:
            if (wParam == SC_SCREENSAVE || wParam == SC_MONITORPOWER) {
                return 1;
            }
            if (wParam == SC_KEYMENU) {
                return 0;
            }
            break;

        case MM_MCINOTIFY:
            if (lParam == g_0079eedc) {
                fn_46c240((int)wParam);
                return 0;
            }
            if (lParam == g_007a0328) {
                fn_46d2c0((int)wParam, (int)lParam);
                return 0;
            }
            return 0;
        }
    }

    return DefWindowProcA(hWnd, Msg, wParam, lParam);
}
