typedef void *HWND;
typedef void *HINSTANCE;
typedef unsigned int UINT;
typedef long LPARAM;
typedef int (__stdcall *DLGPROC)(HWND, UINT, UINT, int);

__declspec(dllimport) int __stdcall ShowCursor(int bShow);
__declspec(dllimport) HWND __stdcall CreateDialogParamA(HINSTANCE, const char *, HWND, DLGPROC, LPARAM);
__declspec(dllimport) int __stdcall ShowWindow(HWND, int);
__declspec(dllimport) void __stdcall Sleep(unsigned int);
__declspec(dllimport) int __stdcall DestroyWindow(HWND);

extern int g_0079eec8;
extern int g_0079eec0;
extern void *g_00a86128;
extern void *g_00a86130;
extern char g_004b7fb0[];

extern int __stdcall fn_47c010(int, void *, int);
extern void __fastcall fn_46c6b0(void);
extern int __fastcall fn_4582e0(int);
extern int __fastcall fn_46b620(int, int, int, int, int, int);

int __fastcall t_46b650(void)
{
    HWND hwnd = 0;
    int hr = 0;
    g_0079eec8 = 0;
    while (1) {
        hr = fn_47c010(0, &g_0079eec0, 0);
        if (hr != (int)0x8878000A) break;
        if (hwnd == 0) {
            hwnd = CreateDialogParamA(g_00a86128, g_004b7fb0, g_00a86130, (DLGPROC)fn_46b620, 0);
            if (hwnd == 0) goto cleanup;
            ShowCursor(1);
            ShowWindow(hwnd, 5);
        }
        Sleep(100);
        fn_46c6b0();
        if (fn_4582e0(0x1B)) break;
        if (g_0079eec8) break;
    }
    if (hwnd != 0) {
        DestroyWindow(hwnd);
        ShowCursor(0);
    }
cleanup:
    return hr == 0;
}
