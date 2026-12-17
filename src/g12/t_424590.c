/*
 * probes/r_424590/cand.c
 */
#include <string.h>

typedef struct Src {
    short a;
    short b;
    short c;
} Src;

typedef struct Dst {
    short f0;
    unsigned char pad2[14];
    int f10;
    short f14;
    short f16;
    short f18;
    unsigned char pad1a[18];
    short f2c;
    short f2e;
    short f30;
    unsigned char pad32[4];
    short f36;
    short f38;
    unsigned char pad3a[4];
    short f3e;
    unsigned char pad40[4];
    int f44;
} Dst;

extern unsigned short g_00a365fa;
extern int g_00a319cc;

void __fastcall t_424590(Src *src, Dst *dst, int unused, int val)
{
    (void)unused;
    dst->f10 = g_00a319cc;
    if (g_00a319cc == 0) {
        return;
    }
    dst->f14 = src->a;
    dst->f16 = src->b;
    {
        short c = src->c;
        dst->f18 = c;
        dst->f38 = 0;
        dst->f3e = 0;
    }
    dst->f0 = 0x1e;
    if (val > 0xfa) val = 0xfa;
    if (val < 0x32) val = 0x32;
    dst->f30 = (short)val;
    dst->f2e = (short)val;
    dst->f2c = (short)val;
    {
        int v = val / 2 + 0x20;
        if (v <= 0xff) {
        memset(&dst->f44, v, 4);
        }
    }
    dst->f36 = g_00a365fa;
}
