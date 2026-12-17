#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * t_40a510 -- Clean C reconstruction of 0x0040a510 (119 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040a510..0x0040a590 (TU 0, GAME).
 * - Semantics: Scans 3 slots (j=2..0, i=0..2) to select a level/weapon slot.
 *   If g_00a68fc2 is set, skips slots while i <= (3 - g_00a68fc2). Otherwise
 *   checks bit j in g_004b5c58->flags (byte at +0x14); on match sets
 *   g_00a68fc2 = 3-i and calls fn_44a250(ctx, 3-i). If no slot found (i>2),
 *   clears g_00a68fc2 and calls fn_44a250(ctx, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: Use 32-bit shift (int mask=1<<j) and test (mask&b) to get
 *   `shl edx,cl; test dl,bl`. Compute val twice for eax/edx split.
 */

typedef struct State_40a510 {
    unsigned char pad[0x14];
    unsigned char flags;
} State_40a510;

extern State_40a510 *g_004b5c58;
extern short g_00a68fc2;

extern void __fastcall fn_44a250(void *ctx, int a2);

void __fastcall t_40a510(void *ctx)
{
    short ax;
    State_40a510 *p;
    int i;
    int j;

    ax = g_00a68fc2;
    p = g_004b5c58;
    i = 0;
    j = 2;

    while (j >= 0) {
        if (ax != 0) {
            int limit;
            limit = 3 - (int)ax;
            if (i <= limit)
                goto next;
        }
        {
            unsigned char b;
            int mask;

            b = p->flags;
            mask = 1 << j;
            if (mask & b) {
                g_00a68fc2 = (short)(3 - i);
                fn_44a250(ctx, 3 - i);
                goto done;
            }
        }
    next:
        i++;
        j--;
    }

done:
    if (i > 2) {
        g_00a68fc2 = 0;
        fn_44a250(ctx, 0);
    }
}
