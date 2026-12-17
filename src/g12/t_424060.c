#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <io.h>
#include <fcntl.h>
#include <string.h>
/*
 * t_424060.c -- reconstruction of PC.EXE 0x00424060 (TU 12, GAME)
 * PORT NOTES:
 * - MSVC 5.0 SP3, __fastcall: ecx=src, edx=out, stack a/b. ret 0x8.
 * - Frame 0xc: int dy + short v[3] (fn_40c460 destination).
 * - a/b are reused as angle storage; short reads go through (short) casts.
 */
typedef struct Obj Obj;
typedef struct Obj2 Obj2;
typedef struct Out Out;

struct Obj {
    unsigned char pad0[0x30];
    void *slots[1];            /* 0x30 */
    unsigned char pad34[0x1cc];
    int x;                     /* 0x200 */
    int y;                     /* 0x204 */
    int z;                     /* 0x208 */
    unsigned char pad20c[0xc8];
    short field_2d4;           /* 0x2d4 */
    unsigned char pad2d6[0x2b];
    unsigned char count;       /* 0x301 */
};

struct Obj2 {
    unsigned char pad0[0x60];
    void *field_60;            /* 0x60 */
    unsigned char pad64[0x19c];
    int x;                     /* 0x200 */
    int y;                     /* 0x204 */
    int z;                     /* 0x208 */
};

struct Out {
    short field_00;            /* 0x00 */
    unsigned char pad02[6];
    Obj *obj;                  /* 0x08 */
    unsigned char pad0c[8];
    short x;                   /* 0x14 */
    short y;                   /* 0x16 */
    short z;                   /* 0x18 */
    unsigned char pad1a[2];
    short field_1c;            /* 0x1c */
    short field_1e;            /* 0x1e */
    short field_20;            /* 0x20 */
    unsigned char pad22[2];
    short field_24;            /* 0x24 */
    short field_26;            /* 0x26 */
    short field_28;            /* 0x28 */
    unsigned char pad2a[0x16];
    int power;                 /* 0x40 */
};

extern void *g_00a30b58[];
extern void *g_00a30b5c[];
extern int g_00a2d880, g_00a2d884, g_00a2d888;
extern int g_00a2d890, g_00a2d894, g_00a2d898;
extern int g_00a2d8a0, g_00a2d8a4, g_00a2d8a8;

extern void __fastcall fn_40c460(void *src, void *dst);
extern short __fastcall fn_40cff0(int a);
extern short __fastcall fn_40d010(int a);
extern void __fastcall fn_41ad30(Obj *o, short *p1, short *p2);
extern int __fastcall fn_41ae40(int v);
extern int __fastcall fn_41ae90(int a, int b);
extern int __fastcall fn_4201e0(int a);
extern int __fastcall fn_441530(int a);

void __fastcall t_424060(void *src, Out *out, int i1, int i2)
{
    Obj2 *o1;
    Obj *o2;
    int dy;
    short v[3];
    short a, b;
    int adj;
    int sv;

    o1 = 0;
    if (i1)
        o1 = (Obj2 *)g_00a30b58[i1];
    o2 = (Obj *)g_00a30b5c[i2];
    if (!o2)
        return;
    if (!o2->slots[o2->count])
        return;
    out->obj = o2;
    out->field_00 = 0x18;
    fn_40c460(o2->slots[o2->count], &out->x);

    if (o1) {
        int dx;
        int dz;
        int dist;

        fn_40c460(o1->field_60, v);
        dx = (o1->x - o2->x) >> 8;
        dy = (o1->y - o2->y) >> 4;
        dz = (o1->z - o2->z) >> 8;
        b = fn_41ae90(dx, dz) << 4;
        dist = fn_41ae40(dx * dx + dz * dz);
        a = fn_41ae90(dy, dist) << 4;
        out->power = dist + 0x64;
    } else {
        fn_41ad30(o2, &b, &a);
        a = o2->field_2d4;
        if (src) {
            short *p = (short *)src;
            int ex = p[0] - out->x;
            int ez = p[2] - out->z;
            int ey = p[1] - out->y;
            out->power = fn_41ae40(ez * ez + ey * ey + ex * ex) + 0x64;
        } else {
            int s = fn_40d010(b) * 0xBEA >> 14;
            int c = fn_40cff0(b) * 0xBEA >> 14;
            int val;

            val = fn_40cff0(a);
            if (val)
                val = fn_40d010(a) * 0xBEA / fn_40cff0(a);
            g_00a2d890 = out->x;
            g_00a2d894 = out->y;
            g_00a2d898 = out->z;
            g_00a2d880 = out->x - s;
            g_00a2d884 = out->y + val;
            g_00a2d888 = out->z + c;
            if (fn_441530(7))
                out->power = fn_41ae40(
                    (g_00a2d8a0 - out->x) * (g_00a2d8a0 - out->x) +
                    (g_00a2d8a4 - out->y) * (g_00a2d8a4 - out->y) +
                    (g_00a2d8a8 - out->z) * (g_00a2d8a8 - out->z));
            else
                out->power = 0xBEA;
        }
    }

    out->field_1e = b;
    out->field_20 = a;

    {
        int q = out->power / 10;
        out->field_1c = 0;
        adj = fn_4201e0(q);
        out->power -= adj;
    }
    sv = fn_40cff0(a);
    if (sv)
        sv = fn_40d010(a) * adj / fn_40cff0(a);
    out->field_24 = (short)(fn_40d010(b) * adj >> 14);
    out->field_26 = (short)sv;
    out->field_28 = (short)(fn_40cff0(b) * adj >> 14);
    out->x -= out->field_24;
    out->y += out->field_26;
    out->z += out->field_28;
}
