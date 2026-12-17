#include <stdio.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457590..0x004575CE (62 bytes). TU 26 (GAME).
 * - Function: __fastcall t_457590(int arg1, int arg2, int arg3, int arg4) -> int
 *   Packs selected bitfields from four inputs into a single 32-bit result.
 *   Callee cleans 8 bytes (two stack args) => __fastcall(ecx=a, edx=b, stack c,d).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

int __fastcall t_457590(int a, int b, int c, int d)
{
    unsigned int v;
    int hi;
    int lo;

    v = (unsigned int)(b & 3);
    hi = a & 3;
    hi <<= 2;
    v |= (unsigned int)hi;
    hi = d;
    lo = hi & 0x100;
    v <<= 3;
    hi &= 0x200;
    v |= (unsigned int)hi;
    hi = c;
    hi >>= 2;
    hi &= 0xF0;
    lo |= hi;
    v <<= 2;
    lo >>= 4;
    v |= (unsigned int)lo;
    return (int)v;
}
