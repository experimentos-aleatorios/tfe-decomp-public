#include <string.h>

/*
 * probes/r_46f850/READABLE.c -- Clean C reconstruction of 0x0046f850 (29 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f850..0x0046f870 (TU 30).
 * - Semantics: copies `count` bytes from `src` to `dst`; compiles to the CRT
 *   memcpy intrinsic pattern (rep movsd/rep movsb) under /O2.
 * - Calling convention: __fastcall (dst in ECX, src in EDX, count is stack arg).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), verify --plant PLANT OK, lawcheck CLEAN.
 */

void * __cdecl memcpy(void *dst, const void *src, unsigned int count);

void __fastcall t_46f850(void *dst, const void *src, unsigned int count)
{
    memcpy(dst, src, count);
}
