/*
 * probes/r_496a20/READABLE.c -- Clean C reconstruction of 0x00496a20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496a20..0x00496a35 (21 B code / 32 B span, TU 101).
 * - Semantics: __fastcall zero fill. ECX=dst, EDX=size; fills size bytes at
 *   dst with 0 using DWORD rep stosd then byte rep stosb for tail.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 21/32 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

void * __cdecl memset(void *dst, int val, unsigned int size);

void __fastcall t_496a20(void *dst, unsigned int size)
{
    memset(dst, 0, size);
}
