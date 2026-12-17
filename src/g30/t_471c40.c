#include <string.h>

/*
 * probes/r_471c40/READABLE.c -- Clean C reconstruction of 0x00471c40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471c40 (136 B code / 144 B span, TU 30).
 * - Semantics: Copies the input string into a 256-byte stack buffer via
 *   strcpy, then runs init/normalize/check helpers on that buffer. If the
 *   check (fn_49e990) returns -1, returns 0. Otherwise finalizes the buffer,
 *   normalizes it again, runs the check on the original argument, and
 *   returns 1.
 * - Globals/callees: fn_471170, fn_45c040, fn_49e990, fn_45bae0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

char * __cdecl strcpy(char *dst, const char *src);

extern void __fastcall fn_471170(char *buf);
extern void __fastcall fn_45c040(char *buf);
extern int __cdecl fn_49e990(char *buf);
extern void __fastcall fn_45bae0(char *buf);

int __fastcall t_471c40(char *arg)
{
    char buf[256];

    strcpy(buf, arg);
    fn_471170(buf);
    fn_45c040(buf);
    if (fn_49e990(buf) == -1) {
        return 0;
    }
    fn_45bae0(buf);
    fn_45c040(buf);
    fn_49e990(arg);
    return 1;
}
