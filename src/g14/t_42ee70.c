/*
 * probes/r_42ee70/READABLE.c -- Clean C reconstruction of 0x0042ee70
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042ee70..0x0042ef10 (TU 14, GAME, 158 B code / 160 B span).
 * - Signature: short __fastcall t_42ee70(short idx).
 * - Semantics: Looks up a 0x14-stride slot by idx. If flag==0xFF, calls fn_42e5c0(1,idx)
 *   and returns 1. If flag==0, returns 0. Otherwise tests a bitmask via fn_4581b0;
 *   on result 0 or 3 clears the flag and returns 0. If g_004c6538 - time > 10000,
 *   returns 1 if obj->flags & 0x02, else calls fn_42e5c0(0,idx) and returns 0.
 *   Falls through to return 0 in the non-stale case.
 * - Layout: three same-stride (0x14) views share the index: g_00a37260 (obj ptr at +0),
 *   g_00a3726c (short flag at +0), g_00a37270 (int time at +0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>

typedef struct Obj {
    unsigned char pad[8];
    unsigned char flags;
} Obj;

typedef struct Entry14 {
    Obj *p;
    unsigned char pad[0x10];
} Entry14; /* sizeof == 0x14 */

typedef struct Slot20 {
    short flag;
    unsigned char pad[0x12];
} Slot20; /* sizeof == 0x14 */

typedef struct TimeSlot {
    int time;
    unsigned char pad[0x10];
} TimeSlot; /* sizeof == 0x14 */

extern Entry14 g_00a37260[];
extern Slot20 g_00a3726c[];
extern TimeSlot g_00a37270[];
extern int g_004c6538;

extern void __fastcall fn_42e5c0(int a, short index);
extern int __fastcall fn_4581b0(int mask);

short __fastcall t_42ee70(short idx)
{
    short w = g_00a3726c[idx].flag;

    if (w == 0xFF) {
        fn_42e5c0(1, idx);
        return 1;
    }
    if (w == 0) {
        return 0;
    }
    {
        int r = fn_4581b0(1 << idx);
        if (r == 0 || r == 3) {
            g_00a3726c[idx].flag = 0;
            return 0;
        }
        if (g_004c6538 - g_00a37270[idx].time > 10000) {
            if (g_00a37260[idx].p->flags & 2) {
                return 1;
            }
            fn_42e5c0(0, idx);
            return 0;
        }
    }
    return 1;
}
