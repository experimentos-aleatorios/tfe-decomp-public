#include <stdio.h>
/*
 * probes/r_410040/cand.c -- Clean C reconstruction of 0x00410040
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00410040..0x004100ef (170 B code / 176 B span)
 * - Semantics: Checks an object's audio/animation sub-structure; counts active
 *   entries, computes a rate threshold from timing fields and a global clock,
 *   and if exceeded calls fn_42e740 to trigger an update.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Entry {
    short field_0;
    short field_2;
    short field_4;
    short field_6;
} Entry; /* 0x8 */

typedef struct Sub {
    unsigned char pad0[2];
    unsigned char field_2;
    unsigned char field_3;
    unsigned char pad4[1];
    unsigned char field_5;
    unsigned char pad6[2];
    unsigned int  field_8;
    unsigned short *field_c;
    unsigned char pad10[4];
    Entry *field_14;
} Sub;

typedef struct Obj18 {
    unsigned char pad0[4];
    Sub *field_4;
    unsigned char pad8[16];
    int field_18;
} Obj18;

typedef struct Obj0 {
    unsigned char pad0[8];
    Obj18 *field_8;
} Obj0;

typedef struct This {
    Obj0 *field_0;
} This;

extern int g_004c6538;
extern void __fastcall fn_42e740(int slot, int a, int b, void *ctx);

void __fastcall t_410040(This *self)
{
    Obj0 *a;
    Obj18 *b;
    Sub *s;
    int n;
    int count;
    Entry *e;
    int tmp;
    int delta;
    int threshold;
    int div;

    a = self->field_0;
    b = a->field_8;
    if (a == 0)
        return;

    s = b->field_4;
    if (s == 0)
        return;
    if (s->field_8 & 0x20)
        return;

    n = (unsigned char)s->field_3;
    tmp = 0;
    count = 0;
    if (n > 0) {
        e = s->field_14;
        do {
            if (e->field_0 == 1) {
                tmp = e->field_4;
                if (tmp != 0)
                    count++;
            }
            e++;
            n--;
        } while (n != 0);
    }

    if (count == 0)
        return;

    {
        unsigned char idx = s->field_2;
        div = (int)s->field_c[idx - 1] / count;
    }

    delta = g_004c6538 - b->field_18;
    delta = delta * (unsigned char)s->field_5;
    threshold = delta / 100;
    if (threshold > div) {
        b->field_18 = g_004c6538;
        fn_42e740(tmp, 0x2666, 1, self);
    }
}
