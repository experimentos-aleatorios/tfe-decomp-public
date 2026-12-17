#include <stdlib.h>
#include <string.h>
/*
 * src/g00/t_40dcf0.c -- Clean C reconstruction of 0x0040dcf0
 * (game exe VA 0x0040dcf0..0x0040dd90, 150 B code / 160 B span, TU 0, GAME).
 *
 * PORT NOTES:
 * - __fastcall(Obj *obj, unsigned short value, unsigned char extra), ret 0x4.
 * - Manages a 2-entry table at obj+0x1e0 (short count; arr0[2], arr1[2], arr2[2]):
 *   if lo byte of value is found in arr0, removes it by shifting arr0/arr1 down;
 *   otherwise if count != 2, appends (lo, hi, extra) and increments count.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (160/160 B span, differing=0, relocs=0),
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    unsigned char pad[0x1e0];
    short count;
    unsigned char arr0[2];
    unsigned char arr1[2];
    unsigned char arr2[2];
} Obj;

void __fastcall t_40dcf0(Obj *obj, unsigned short value, unsigned char extra)
{
    int i;
    short c;
    unsigned char *bp;
    short *p;
    short count;
    unsigned short hi;
    unsigned short lo;

    lo = (unsigned short)(value & 0x00ffu);
    hi = (unsigned short)((value >> 8) & 0x00ffu);
    count = obj->count;
    p = &obj->count;
    bp = (unsigned char *)p;
    c = count;
    for (i = 0; i < c; i++) {
        if ((unsigned short)bp[i + 2] == lo) {
            short newCount = count - 1;
            *p = newCount;
            if (i < newCount) {
                int base = -2 - (int)bp;
                unsigned char *q = bp + i + 2;
                do {
                    q[0] = q[1];
                    q[2] = q[3];
                    q++;
                } while (base + (int)q < *p);
            }
            return;
        }
    }

    if (count != 2) {
        bp[c + 2] = (unsigned char)lo;
        bp[*p + 4] = (unsigned char)hi;
        bp[*p + 6] = extra;
        (*p)++;
    }
}
