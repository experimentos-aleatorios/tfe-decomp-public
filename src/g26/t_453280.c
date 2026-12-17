/* PORT NOTES */
#include <stdlib.h>

typedef struct Tbl5 {
    short v0;
    short v1;
    short v2;
    short v3;
    short v4;
} Tbl5;

extern Tbl5 g_00a69370[];

short __fastcall t_453280(short first, int count, short last)
{
    int bestDist;
    int bestIdx;
    int i;
    Tbl5 *p;
    short d;
    short a;
    short b;
    int idx;

    if (count == 0) {
        return first;
    } else {
        bestDist = 0x10000;
        bestIdx = 0;
        for (i = 0; i < count; i++) {
            p = &g_00a69370[i];
            d = (short)(p->v0 - first);
            if (abs(d) < abs(bestDist)) {
                bestDist = d;
                bestIdx = i + i;
            }
            d = (short)(p->v1 - first);
            if (abs(d) < abs(bestDist)) {
                bestDist = d;
                bestIdx = i + i + 1;
            }
        }
        if (bestIdx & 1) {
            bestIdx >>= 1;
            a = g_00a69370[bestIdx].v1;
            if (last) {
                bestIdx++;
                if (bestIdx >= count)
                    bestIdx -= count;
                b = g_00a69370[bestIdx].v0;
            }
        } else {
            bestIdx >>= 1;
            a = g_00a69370[bestIdx].v0;
            if (last) {
                bestIdx--;
                b = a;
                if (bestIdx < 0)
                    bestIdx += count;
                a = g_00a69370[bestIdx].v1;
            }
        }
        if (last == 0)
            d = a;
        else if (a > b)
            d = (short)(((int)a + (int)b + 0x10000) >> 1);
        else
            d = (short)(((int)a + (int)b) >> 1);
        return d;
    }
}
