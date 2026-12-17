#include <stdlib.h>

typedef struct ObjF0 {
    unsigned char _p0[0x16];
    unsigned char f16;
    unsigned char _pad17;
    unsigned char f18;
    unsigned char _p19[0x24 - 0x19];
    short f24;
} ObjF0;

typedef struct Item_414980 {
    ObjF0 *f0;
    unsigned char _p0[0x08];
    short x, y, z;
    unsigned char _p1[0x20 - 0x12];
    int f20, f24;
    unsigned char _p2[0x2c - 0x28];
    unsigned char f2c;
    unsigned char _p3[0x30 - 0x2d];
    unsigned char f30;
} Item_414980;

extern unsigned int *g_004b5c58;
extern Item_414980 *g_00a312e4[432];
extern unsigned int g_004c64b8;

extern Item_414980 * __fastcall fn_414980(unsigned short key);
extern void __fastcall fn_414ad0(Item_414980 *src, Item_414980 *dst);
extern int __fastcall fn_418d80(void);
extern void __fastcall fn_415290(Item_414980 *a, int b);
extern void __fastcall fn_42ef10(void);

void __fastcall t_445b80(void)
{
    Item_414980 *collected[16];
    int count = 0;

    if (*g_004b5c58 & 0x300000)
        return;

    {
        Item_414980 *it = fn_414980(0x49);
        if (!(it->f2c & 0x04))
            return;
    }

    {
        int i;
        for (i = 0; i < 432; i++) {
            Item_414980 *it = g_00a312e4[i];
            if (it && it->f30 == 0x7f) {
                unsigned char al = it->f2c;
                if ((al & 0x04) && !(al & 0x08))
                    return;
            }
        }
    }

    {
        int i;
        Item_414980 **out = collected;
        for (i = 0; i < 432; i++) {
            Item_414980 *it = g_00a312e4[i];
            if (it && it->f30 == 0x85) {
                Item_414980 *second = g_00a312e4[it->f0->f24];
                if (!(second->f2c & 0x04)) {
                    *out = it;
                    count++;
                    out++;
                }
            }
        }
    }

    if (count != 0) {
        int ebx;
        Item_414980 *cur = (Item_414980 *)g_004c64b8;
        if (cur) {
            Item_414980 *arr = g_00a312e4[cur->f0->f24];
            ObjF0 *o = arr->f0;
            if (o->f16 - o->f18 < 0xbe)
                ebx = o->f16 - o->f18 + 0x3c;
            else
                ebx = 0xfa;
        } else {
            ebx = 0xfa;
        }
        {
            int r = fn_418d80();
            int rem = r % count;
            int index = abs(rem);
            Item_414980 *sel = collected[index];
            Item_414980 *dest;
            g_004c64b8 = (unsigned int)sel;
            dest = g_00a312e4[sel->f0->f24];
            fn_414ad0(sel, dest);
            fn_415290(dest, 4);
            dest->f0->f16 = (unsigned char)ebx;
            dest->f0->f18 = 1;
        }
    } else {
        Item_414980 *a;
        g_004c64b8 = 0;
        a = fn_414980(0x35);
        fn_415290(a, 4);
        fn_42ef10();
    }
}
