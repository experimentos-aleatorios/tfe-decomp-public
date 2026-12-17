/*
 * src/g12/t_423a70.c -- Clean C reconstruction of 0x00423a70 (TU 12, GAME).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423a70..0x00423bc0 (336 B code / 336 B span, 6 relocs).
 * - Semantics: initializes a type-14 projectile/effect record targeting g_00a30b5c[idx],
 *   computes initial ramp field f40, optional yaw/pitch angles (a1e, a20) from pos to
 *   target (mx, my, mz) via fn_41ae40 (sqrt) and fn_41ae90 (atan2), and spawns sound
 *   slot via fn_42e740.
 * - Note: when pos == NULL, `dist` is left uninitialized matching Kalisto's original C.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <io.h>

typedef struct Out {
    short type;
    short pad02;
    short w04;
    short w06;
    int fc;
    int depth;
    char p10[12];
    short a1c;
    short a1e;
    short a20;
    char p22[30];
    int f40;
} Out;

typedef struct Tgt {
    char p[0x200];
    int mx;
    int my;
    int mz;
} Tgt;

extern int g_00a30b5c[];
extern short g_00a37ca6;
extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);

void __fastcall t_423a70(short *pos, Out *out, int wVal, int idx)
{
    int val, dx = 0, dy = 0, ang = 0, dist;
    short *p = pos;

    val = g_00a30b5c[idx];
    if (!val)
        return;

    out->depth = 0;
    out->fc = val;
    out->type = 14;
    out->a20 = 0;
    out->a1e = 0;
    out->a1c = 0;
    out->f40 = 0;
    do {
        out->f40 += out->f40 / 7 + 0x100;
    } while (out->f40 * 364 / 5461 < 364);
    out->w04 = (short)wVal;
    out->w06 = (short)(wVal >> 16);
    if (p != 0) {
        short ax;
        ax = -abs(p[0]);
        dy = p[2];
        p[0] = ax;
        dx = -((((Tgt *)val)->mx >> 8) + ax);
        dy -= ((Tgt *)val)->mz >> 8;
        ang = (((Tgt *)val)->my >> 4) - p[1];
        dist = fn_41ae40((dx * dx) + (dy * dy));
    }
    out->a1e = (short)((-fn_41ae90(dx, dy) - 0x400) & 0xfff);
    out->a20 = (short)((fn_41ae90(dist, ang) - 0x400) & 0xfff);
    fn_42e740(g_00a37ca6, 0x2666, 0, val);
}
