#include <string.h>

/*
 * probes/r_45ae80/READABLE.c -- Clean C reconstruction of 0x0045ae80
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ae80 (TU 26, 138 B code / 144 B span).
 * - Semantics: Copies input path to a 256-byte stack buffer via intrinsic
 *   strcpy, normalizes it with fn_471170 and fn_45c040, then queries with
 *   fn_471230(buf, 0). On failure (-1), returns 1 if GetLastError() ==
 *   ERROR_SHARING_VIOLATION (32), else 0. On success, passes the result
 *   to fn_45b0e0 and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef unsigned long DWORD;

__declspec(dllimport) DWORD __stdcall GetLastError(void);

extern void __fastcall fn_471170(char *path);
extern void __fastcall fn_45c040(char *path);
extern int __fastcall fn_471230(char *path, int flags);
extern void __fastcall fn_45b0e0(int value);

char *__cdecl strcpy(char *dst, const char *src);
#pragma intrinsic(strcpy)

int __fastcall t_45ae80(const char *path)
{
    char buf[256];

    if (path == 0) {
        return 0;
    }

    strcpy(buf, path);

    fn_471170(buf);
    fn_45c040(buf);

    {
        int result = fn_471230(buf, 0);
        if (result == -1) {
            DWORD err = GetLastError();
            return err == 32;
        }
        fn_45b0e0(result);
    }

    return 1;
}
