#include <string.h>

/*
 * probes/r_45d620/cand.c -- Clean C reconstruction of 0x0045d620
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045d620..0x0045d660 (57 B code / 64 B span).
 * - Semantics: Calls SetWindowTextA(g_00a86130, text), copies the
 *   NUL-terminated string into g_00a86020, returns 1.
 * - Globals: g_00a86130 = HWND, g_00a86020 = title buffer.
 * - IAT: USER32.dll!SetWindowTextA at 0x004aa208.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef int (__stdcall *PFN_SetWindowTextA)(void *hWnd, const char *lpString);

extern void *g_00a86130;
extern char g_00a86020[];
extern PFN_SetWindowTextA g_004aa208;

char *__cdecl strcpy(char *dst, const char *src);

int __fastcall t_45d620(char *text)
{
    g_004aa208(g_00a86130, text);
    strcpy(g_00a86020, text);
    return 1;
}
