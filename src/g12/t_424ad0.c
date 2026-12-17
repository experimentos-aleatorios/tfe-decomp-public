#include <stdio.h>
#include <stddef.h>

typedef struct Node {
    short field_0;
    unsigned char pad2[0x0e];
    int field_10;
    unsigned char pad14[0x48 - 0x14];
} Node;

extern int g_00a366a8;
extern Node *g_00a366ac;

/* PORT NOTES:
 * Target: PC.EXE VA 0x00424ad0..0x00424b5e (142 B code / 144 B span, TU 12).
 * Semantics: 4-way unrolled scan over g_00a366ac[0..g_00a366a8/4) lanes spaced
 * by quarter-count; returns first node with field_0 == 0, clearing field_10.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
Node *__fastcall t_424ad0(void)
{
    int count;
    int quarter;
    int i;
    Node *p0;
    Node *p1;
    Node *p2;
    Node *p3;

    count = g_00a366a8;
    if (count == 0) {
        return NULL;
    }

    quarter = count / 4;
    p0 = g_00a366ac;
    p1 = p0 + quarter;
    p2 = p1 + quarter;
    p3 = p2 + quarter;

    for (i = 0; i < quarter; i++) {
        if (p0->field_0 == 0) {
            p0->field_10 = 0;
            return p0;
        }
        if (p1->field_0 == 0) {
            p1->field_10 = 0;
            return p1;
        }
        if (p2->field_0 == 0) {
            p2->field_10 = 0;
            return p2;
        }
        if (p3->field_0 == 0) {
            p3->field_10 = 0;
            return p3;
        }
        p0++;
        p1++;
        p2++;
        p3++;
    }

    return NULL;
}
