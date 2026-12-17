/*
 * probes/r_46f930/cand.c -- Clean C reconstruction of 0x0046f930 (124 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f930..0x0046f9b0 (TU 30, GAME).
 * - Semantics: Window enum/callback-style check. Gets class name of hwnd;
 *   if class is "LIBSYS2", gets window text and compares to g_00a86020;
 *   if both match, increments *pCount. Always returns 1.
 * - Inputs: hwnd (window handle), pCount (int* counter to increment on match).
 * - Globals/strings: g_004b8ba0 "LIBSYS2", g_00a86020 (comparison string).
 * - Callees: fn_49e460 (string compare), USER32 GetClassNameA/GetWindowTextA.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct HWND__ { int unused; } *HWND;

__declspec(dllimport) int __stdcall GetClassNameA(HWND hWnd, char *lpClassName, int nMaxCount);
__declspec(dllimport) int __stdcall GetWindowTextA(HWND hWnd, char *lpString, int nMaxCount);
extern int __cdecl fn_49e460(const char *a, const char *b);

extern const char g_004b8ba0[]; /* "LIBSYS2" */
extern const char g_00a86020[];

int __stdcall t_46f930(HWND hWnd, int *pCount)
{
    char buf[256];

    if (GetClassNameA(hWnd, buf, 256) != 0) {
        if (fn_49e460(buf, g_004b8ba0) == 0) {
            if (GetWindowTextA(hWnd, buf, 256) != 0) {
                if (fn_49e460(buf, g_00a86020) == 0) {
                    (*pCount)++;
                }
            }
        }
    }
    return 1;
}
