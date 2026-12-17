/*
 * src/g00/t_42dd70.c -- Clean C reconstruction of 0x0042dd70 (61 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042dd70..0x0042ddaf (TU 14, GAME).
 * - Semantics: Allocates (via fn_408ed0) a buffer rounded up to 4 bytes from `size`,
 *   zero-fills it byte-wise, returns pointer or NULL on allocation failure.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 61/61 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

#include <string.h>

extern void* __fastcall fn_408ed0(int size);

void* __fastcall t_42dd70(int size)
{
    int n = size;
    void* p;
    if (n & 3) {
        n += 4;
        n &= ~3;
    }
    p = fn_408ed0(n);
    if (p != 0) {
        memset(p, 0, n);
    } else {
        return 0;
    }
    return p;
}
