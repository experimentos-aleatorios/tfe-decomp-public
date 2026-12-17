/*
 * src/g00/t_4201e0.c -- Clean C reconstruction of 0x004201e0 (28 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004201e0..0x00420200 (TU 12).
 * - Semantics: If a == 0 returns 0; otherwise returns abs(fn_418d80(a) % a).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B (28 code + 4 align), 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

#include <stdlib.h>

extern int __fastcall fn_418d80(int a);

int __fastcall t_4201e0(int a)
{
    int r;
    if (a) {
        r = fn_418d80(a) % a;
        return abs(r);
    }
    return 0;
}
