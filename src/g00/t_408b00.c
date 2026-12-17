#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * src/g00/t_408b00.c -- Clean C reconstruction of 0x00408b00 (363 B / 368 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00408b00..0x00408c70 (TU 0, GAME).
 * - Scans parallel 10-byte record queues queue2[200] (0x00a69370) and
 *   queue1[200] (0x00a69b40) in the shared state block (see t_408140.c).
 *   Because queue2[200] immediately precedes queue1[200] at -200 records
 *   (-0x7d0 B), PC.EXE addresses queue2[i] via [ecx - 0x7d0] off the queue1
 *   pointer p (&g_00a69b40[i]).
 * - Compares a coordinate against normal or wrap-around ranges, then tests
 *   flags against two caller-supplied masks. Uses the abs() intrinsic.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Range408 {
    short lo;
    short hi;
    unsigned char pad4[6];
} Range408;

typedef struct Entry408 {
    short f0;
    short f2;
    short f4;
    short f6;
    unsigned char pad8;
    unsigned char flags;
} Entry408;

typedef union TableItem408 {
    Range408 range;
    Entry408 entry;
} TableItem408;

#define RANGE_COUNT 200

extern int g_00a6a310;
extern TableItem408 g_00a69b40[];

int __fastcall t_408b00(short val, int mask1, int mask2)
{
    int result = 0;
    int i = 0;

    for (; i < g_00a6a310; i++) {
        TableItem408 *p = &g_00a69b40[i];
        short metric = 0;
        int hi0;
        short f0 = p->entry.f0;
        short f4 = p->entry.f4;
        short f6 = p->entry.f6;

        if ((val >= f0 && val <= p->entry.f2) ||
            (f0 > p->entry.f2 && (val >= f0 || val <= p->entry.f2))) {
            if ((val >= f4 && val <= f6) || (f4 > f6 && (val >= f4 || val <= f6))) {
                short t;
                if (f4 > f6) { t = f4; f4 = f6; f6 = t; }
                hi0 = f6;
                if (val < f4 + (f6 - f4) / 2)
                    metric = val - (f4 + hi0) / 2 + 0x4000;
                else
                    metric = (f4 + hi0) / 2 - val + 0x4000;
            }
        } else if (!((val >= p[-RANGE_COUNT].range.lo && val <= p[-RANGE_COUNT].range.hi) ||
                     (p[-RANGE_COUNT].range.lo > p[-RANGE_COUNT].range.hi &&
                      (val >= p[-RANGE_COUNT].range.lo || val <= p[-RANGE_COUNT].range.hi)))) {
            continue;
        }

        {
            int flags = p->entry.flags;
            if (abs(metric) < 0x1776 && (flags & 6)) {
                result = 1;
                if ((flags & 2) && (mask1 & flags))
                    return flags;
                if ((flags & 4) && (mask2 & flags))
                    return flags;
            }
        }
    }
    return result;
}
