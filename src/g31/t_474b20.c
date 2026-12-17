/*
 * probes/r_474b20/cand.c -- Clean C reconstruction of 0x00474b20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00474b20..0x00474bcb (171 B code / 176 B span).
 * - Semantics: Reads window title text with USER32!GetWindowTextA into a
 *   256-byte stack buffer, searches for the "[run]" marker (g_004bd780).
 *   When found writes 1 through outFlag and returns 0, else returns 1.
 * - Inputs: hwnd (HWND), outFlag (int *).  __stdcall, 2 args, ret 8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>

typedef struct HWND__ { int unused; } *HWND;

typedef int (__stdcall *PFN_GetWindowTextA)(HWND, char *, int);
extern PFN_GetWindowTextA g_004aa228;
extern const char g_004bd780[];

int __stdcall t_474b20(HWND hwnd, int *outFlag)
{
    char buf[256];
    const char *needle = g_004bd780;
    int needleLen;
    int bufLen;
    int i;
    int j;

    g_004aa228(hwnd, buf, 256);

    needleLen = strlen(needle);
    bufLen = strlen(buf);

    for (i = 0; i < bufLen - needleLen; i++) {
        for (j = 0; j < needleLen && needle[j] == buf[i + j]; j++) {
        }
        if (j == needleLen) {
            *outFlag = 1;
            return 0;
        }
    }

    return 1;
}
