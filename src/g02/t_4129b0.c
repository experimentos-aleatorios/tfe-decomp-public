#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * probes/r_4129b0/cand.c -- Clean C reconstruction of 0x004129b0 (164 B code / 176 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004129b0..0x00412a60 (TU 2, GAME).
 * - Semantics: Guard on g_00a2d7e4 == 0x310. Computes x-offset from param3
 *   as (param3/2 - round_toward_zero_to_8(param3)/8), calls draw helper
 *   fn_4111d0 with globals g_00a2d7cc/g_00a2d7d4/g_00a365dc and computed
 *   coordinates, then bumps g_00a2d7cc by 0x28 and increments g_00a2d7e4.
 * - Calling convention: __fastcall (ecx=param1, edx=param2), 2 stack args,
 *   callee-pops 8 (ret 0x8).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a2d7e4;
extern int g_00a2d7d4;
extern int g_00a365dc;
extern int g_00a2d7cc;

extern void __fastcall fn_4111d0(
    int a1, unsigned char a2, int a3, int a4, int a5, int a6,
    int a7, int a8, int a9, int a10, int a11, int a12,
    int a13, int a14, int a15, int a16, int a17, int a18,
    int a19, int a20);

void __fastcall t_4129b0(int param1, int param2, int param3, int param4)
{
    int p3;

    int p2 = param2;
    if (g_00a2d7e4 == 0x310)
        return;

    p3 = param3;

    fn_4111d0(
        g_00a2d7cc,
        0,
        0x80, 0x80, 0x80,
        param1, p2,
        param1 + (p3 / 2 - p3 / 8), p2 + (p3 / 2 - p3 / 8),
        0x76, 0x80, 0x7f, 0x80,
        0x76, 0x88, 0x7f, 0x88,
        g_00a365dc - 1,
        param4,
        g_00a2d7d4);

    g_00a2d7cc += 0x28;
    g_00a2d7e4++;
}
