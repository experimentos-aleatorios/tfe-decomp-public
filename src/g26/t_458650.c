#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * src/g26/t_458650.c -- Clean C reconstruction of 0x00458650 (289 B code / 304 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458650..0x00458780 (TU 26, GAME).
 * - Semantics: Builds a fixed-point 3x3 rotation matrix (12-bit fractional shift)
 *   from 3 Euler angle shorts indexed into 4096-entry sin/cos lookup tables
 *   g_00535858 / g_0053d858 (0xFFF mask), writing 9 shorts to out[] and returning out.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00535858[8192];
extern int g_0053d858[8192];

short *__fastcall t_458650(const short *angles, short *out)
{
    short a0;
    unsigned short a1, a2;
    int s0, c0, s1, c2, s2, c1;

    a0 = angles[0];
    s0 = g_00535858[a0 & 0xFFF];
    c0 = g_0053d858[(-a0) & 0xFFF];
    a1 = angles[1];
    s1 = g_00535858[a1 & 0xFFF];
    c2 = g_0053d858[a1 & 0xFFF];
    a2 = angles[2];
    s2 = g_00535858[a2 & 0xFFF];
    c1 = g_0053d858[a2 & 0xFFF];

    out[0] = (short)((s2 * s1) >> 12);
    out[1] = (short)((-(c1 * s1)) >> 12);
    out[2] = (short)c2;
    out[3] = (short)((((-(c2 * c0)) >> 12) * s2 >> 12) + ((c1 * s0) >> 12));
    out[4] = (short)((((c2 * c0) >> 12) * c1 >> 12) + ((s2 * s0) >> 12));
    out[5] = (short)((s1 * c0) >> 12);
    out[6] = (short)((((-(s2 * s0)) >> 12) * c2 >> 12) + ((-(c1 * c0)) >> 12));
    out[7] = (short)((((c2 * s0) >> 12) * c1 >> 12) + ((-(s2 * c0)) >> 12));
    out[8] = (short)((s1 * s0) >> 12);
    return out;
}
