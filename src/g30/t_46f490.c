#include <string.h>

/*
 * probes/r_46f490/READABLE.c -- Clean C reconstruction of 0x0046f490 (51 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f490..0x0046f4d0 (TU 30, 51 B code).
 * - Semantics: If src is non-NULL, copies the NUL-terminated string at src
 *   (including terminator) into the global buffer g_004b8a10 and returns 1;
 *   returns 0 if src is NULL.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (built=64 target_code=51 target_span=64 differing=0),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern char g_004b8a10[];
char * __cdecl strcpy(char *dst, const char *src);

int __fastcall t_46f490(const char *src)
{
    if (src != 0) {
        strcpy(g_004b8a10, src);
        return 1;
    }
    return 0;
}
