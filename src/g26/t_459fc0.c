#include <string.h>

/*
 * probes/r_459fc0/READABLE.c -- Clean C reconstruction of 0x00459fc0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459fc0..0x0045a000 (TU 26, 61 B code / 64 B span).
 * - Semantics: If src is NULL, returns 0. Otherwise sets g_00546ae0 to 1,
 *   copies the NUL-terminated string at src into global buffer g_00546a48
 *   via intrinsic strcpy, and returns 1.
 * - Globals: g_00546ae0 (int flag), g_00546a48 (char destination buffer).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern char g_00546a48[];
extern int g_00546ae0;

char *__cdecl strcpy(char *, const char *);
unsigned int __cdecl strlen(const char *);

#pragma intrinsic(strcpy, strlen)

int __fastcall t_459fc0(char *src)
{
    if (src == 0)
        return 0;

    g_00546ae0 = 1;
    strcpy(g_00546a48, src);
    return 1;
}
