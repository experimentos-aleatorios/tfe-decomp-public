#include <string.h>

/*
 * probes/r_45b050/READABLE.c -- Clean C reconstruction of 0x0045b050 (130 B code / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045b050..0x0045b0e0 (TU 26, GAME).
 * - Semantics: Copies `path` into a 256-byte stack buffer, normalizes it via
 *   fn_471170, then conditionally tries fn_470ef0 when g_00546af8 is set,
 *   fn_45ae80(path) returns 0, and (flags & 0x103) == 0. If that path does
 *   not handle it (or conditions fail), falls through to fn_45c040 + fn_471230.
 * - Inputs: ECX = path (const char*), EDX = flags (unsigned int), __fastcall.
 * - Globals: g_00546af8 gates the optional fn_470ef0 probe path.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B span, 130 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00546af8;
extern int __fastcall fn_45ae80(const char *s);
extern void __fastcall fn_45c040(char *buf);
extern int __fastcall fn_470ef0(char *buf);
extern void __fastcall fn_471170(char *buf);
extern void __fastcall fn_471230(char *buf, unsigned int flags);

char * __cdecl strcpy(char *dst, const char *src);

void __fastcall t_45b050(const char *path, unsigned int flags)
{
    char buf[256];

    strcpy(buf, path);
    fn_471170(buf);

    if (g_00546af8 != 0) {
        if (fn_45ae80(path) == 0) {
            if ((flags & 0x103) == 0) {
                if (fn_470ef0(buf) != 0)
                    return;
            }
        }
    }

    fn_45c040(buf);
    fn_471230(buf, flags);
}
