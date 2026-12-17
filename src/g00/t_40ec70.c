#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040ec70 (TU 0, GAME).
 * - __fastcall; `this` arrives in ecx.
 * - Short angle fields at 0x21a/0x222/0x2a0/0x2a8/0x2ae/0x2da; flags at 0x248.
 */
typedef struct S {
    unsigned char pad0[0x21a];
    short f_21a;
    unsigned char pad1[0x222 - 0x21c];
    short f_222;
    unsigned char pad2[0x248 - 0x224];
    unsigned int f_248;
    unsigned char pad3[0x2a0 - 0x24c];
    short f_2a0;
    unsigned char pad4[0x2a8 - 0x2a2];
    short f_2a8;
    unsigned char pad5[0x2ae - 0x2aa];
    short f_2ae;
    unsigned char pad6[0x2da - 0x2b0];
    short f_2da;
    unsigned char pad7[0x2f0 - 0x2dc];
    unsigned char f_2f0;
} S;

extern int __fastcall fn_41ae40(int x);

int __fastcall t_40ec70(S *s)
{
    int diff = s->f_222;

    diff -= s->f_21a;
    diff >>= 4;

    if (s->f_2a0 != 0) {
        if (!(s->f_248 & 0x20) && s->f_2ae == 0) {
            short cx = s->f_2a0;
            int edi = cx;
            int r = fn_41ae40(edi * edi - diff * s->f_2f0 * 800);

            int a = (edi - r) * 3 / (s->f_2f0 * 2);
            int b = edi * 3 / (s->f_2f0 * 2);

            s->f_2da += (short)(a - b);
        }
        {
            short ax = s->f_21a;
            short cx = ax;

            s->f_248 |= 0x20;
            cx >>= 4;
            s->f_2a8 -= cx;
            s->f_222 -= ax;
            s->f_21a = 0;
        }
    } else {
        s->f_21a = 0;
        return diff;
    }
}
