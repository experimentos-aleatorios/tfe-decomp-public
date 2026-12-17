#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * 0x00453560 (TU 26). __fastcall(Entry *base/ecx, int count/edx).
 * 10-byte entry: w0(+0), w2(+2), flag(+8). Biased cur=base+2.
 * Selection-min by w0 among flag==0, XOR-swap.
 * Returns count when count<=0 or scan completes; returns i when no free slot.
 */
typedef struct Entry {
    short w0;
    short w2;
    short pad4;
    short pad6;
    unsigned char flag;
    char  pad9;
} Entry;

int __fastcall t_453560(Entry *base, int count)
{
    int i, j, k, b, best;

    for (i = 0, j = 1; i < count; i++, j++) {
        if (base[i].flag != 0) {
            for (k = j; k < count; k++)
                if (base[k].flag == 0)
                    break;
            if (k == count)
                return i;
            base[i].w0 = base[k].w0;
            base[i].w2 = base[k].w2;
            base[i].flag = base[k].flag;
            base[k].flag = 1;
        }
        best = i;
        for (b = j; b < count; b++) {
            if (base[b].flag == 0) {
                if (base[b].w0 <= base[best].w0)
                    best = b;
            }
        }
        if (best != i) {
            base[best].w0 ^= base[i].w0;
            base[i].w0 ^= base[best].w0;
            base[best].w0 ^= base[i].w0;
            base[best].w2 ^= base[i].w2;
            base[i].w2 ^= base[best].w2;
            base[best].w2 ^= base[i].w2;
        }
    }
    return count;
}
