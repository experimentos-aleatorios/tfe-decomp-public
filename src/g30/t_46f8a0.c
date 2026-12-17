/*
 * src/g30/t_46f8a0.c -- Clean C reconstruction of 0x0046f8a0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f8a0 (TU 30, GAME).
 * - Semantics: Retrieves the module filename via GetModuleFileNameA into a
 *   256-byte stack buffer, finds the last '\\' by scanning backwards from the
 *   end of the string, truncates any trailing ".ext" component at or after
 *   that position, then copies the basename (after the last '\\') to out.
 * - Caller: 1 direct caller. __fastcall, out in ECX.
 * - Globals: g_00a86128 (HMODULE/module handle passed to GetModuleFileNameA).
 * - Imports: KERNEL32.dll!GetModuleFileNameA (IAT 0x004aa1a8).
 * - Verification: 144/144 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

#include <string.h>

typedef void *HMODULE;
typedef unsigned long DWORD;

#pragma intrinsic(strlen, strcpy)

extern HMODULE g_00a86128;
__declspec(dllimport) DWORD __stdcall GetModuleFileNameA(HMODULE hModule, char *lpFilename, DWORD nSize);

void __fastcall t_46f8a0(char *out)
{
    char buf[256];
    unsigned int i;
    char *p;

    GetModuleFileNameA(g_00a86128, buf, 0xFFu);

    i = (unsigned int)strlen(buf);

    for (;;) {
        p = buf + (unsigned short)i;
        if (*p == '.') {
            *p = '\0';
        }
        if (*p == '\\') {
            break;
        }
        i += 0xFFFF;
    }

    i = (unsigned short)i;
    strcpy(out, buf + i + 1);
}
