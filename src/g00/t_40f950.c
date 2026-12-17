#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
/*
 * probes/r_40f950/cand.c -- Clean C reconstruction of 0x0040f950 (80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040f950 (TU 0 / GAME, 80 B, 2 direct callers).
 * - Signature: int __fastcall t_40f950(Obj *p, int flag, int val)
 *   (ret $0x4 => __fastcall with one stack arg).
 * - Semantics: returns 1 if val falls within the object's active height
 *   range [sum, sum + (field_21a >> 4)] when flag is set, or if the
 *   object's base height sum (field_2b6 + field_2b8) is <= 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj {
    unsigned char _pad0[0x21a];
    short field_21a;
    unsigned char _pad1[0x9a];
    short field_2b6;
    short field_2b8;
} Obj;

int __fastcall t_40f950(Obj *p, int flag, int val)
{
    int a;
    int b;
    int sum;

    if (flag != 0) {
        a = p->field_2b6;
        b = p->field_2b8;
        sum = a + b;
        if (sum < val)
            goto fallback;
        if (sum + (p->field_21a >> 4) <= val)
            goto ret1;
    }

fallback:
    a = p->field_2b6;
    b = p->field_2b8;
    sum = a + b;
    if (sum <= 0)
        goto ret1;
    return 0;
ret1:
    return 1;
}
