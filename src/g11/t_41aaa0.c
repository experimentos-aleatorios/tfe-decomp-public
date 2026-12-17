#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * PORT NOTES:
 * Target: PC.EXE @ 0x0041aaa0 (405 B code / 416 B span), GAME / TU 11.
 * __fastcall(ecx=dst, edx=src). Updates dst position/angle from src path data.
 * Three branches on src->f02 sentinel: 0xfffe (clear flag), 0xffff (init via fn_41a9b0),
 * else interpolate via fn_41aa30, advance path cursor, then smooth dst fields.
 */
typedef struct ObjSrc {
    short f00;
    short f02;
    short f04;
    short f06;
    short pad08;
    short f0a;
    short f0c;
    unsigned char pad0e[10];
    short *f18;
} ObjSrc;

typedef struct ObjDst {
    short f00;
    short f02;
    short f04;
    unsigned char pad06[0x0c];
    short f12;
    unsigned char pad14[0x11c];
    int f130;
    unsigned char pad134[0x20];
    unsigned short f154_pad : 2;
    unsigned short f154_flag : 1;
    unsigned short f154_rest : 13;
} ObjDst;

extern short g_00a371da;
extern unsigned char g_00a5c7b4;

extern int __fastcall fn_41a9b0(ObjSrc *src, ObjDst *dst, int a3, int a4);
extern int __fastcall fn_41aa30(ObjSrc *src, int idx, int mult, int div, int *out0, int *out1, int *out2);
extern int __fastcall fn_41ae90(int dx, int dy);

void __fastcall t_41aaa0(ObjDst *dst, ObjSrc *src)
{
    int out1;
    int out0;
    int out2;
    short ax;
    short cx;
    short bx;
    short *p;
    int val;
    int limit;

    ax = src->f02;
    if (ax == (short)0xfffe) {
        g_00a5c7b4 &= 0xfb;
        return;
    }
    if (ax == (short)0xffff) {
        if (fn_41a9b0(src, dst, 0, 1)) {
            g_00a5c7b4 &= 0xfb;
            return;
        }
        dst->f154_flag = 1;
        g_00a371da = 1;
        return;
    }

    if (fn_41aa30(src, (int)ax, (int)src->f04, (int)src->f06, &out0, &out1, &out2)) {
        g_00a5c7b4 &= 0xfb;
        return;
    }

    src->f04 += 2;
    if (src->f04 > src->f06) {
        src->f04 -= src->f06;
        src->f02 += 2;
        if (src->f02 > src->f00 - 3) {
            g_00a5c7b4 &= 0xfb;
            return;
        }
    }

    val = (int)src->f02 + 6;
    limit = (int)src->f00 - 1;
    if (val > limit) {
        val = limit;
    }

    p = src->f18;
    {
        int idx = val * 3;
        short *entry = p + idx;
        int e0 = (int)entry[0];
        int e1 = (int)entry[1];

        dst->f00 = (short)(dst->f00 + (short)((out0 - (int)dst->f00) / 16));

        dst->f04 = (short)(dst->f04 - (short)((out1 + (int)dst->f04) / 16));

        dst->f02 = (short)(dst->f02 + (short)(((out2 + (int)src->f0c + (int)src->f0a) - (int)dst->f02) / 16));

        {
            int ang = fn_41ae90(e0 - out0, e1 - out1);
            short c12 = dst->f12;
            dst->f130 = 4;
            dst->f12 = (short)(c12 + (short)((ang - (int)c12) / 4));
        }
    }
}
