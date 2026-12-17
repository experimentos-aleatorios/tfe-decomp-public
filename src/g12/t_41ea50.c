#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041ea50..0x0041ec90 (GAME / TU 12), 571 B code / 576 B span.
 * - Semantics: Entity collision / avoidance probe against g_00a30b5c[41]; checks
 *   flag masks, vertical separation, 2D radius, and appends normalized tangent
 *   vectors to g_00a5c000[g_00a5c220++].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: Indexed `for (i = 0; i < 41; i++)` strength-reduces to signed
 *   `jl 0x41ea9b` over `g_00a30b5c` without pointer casts; inner `{ int t200, t208; }`
 *   block isolates radius/delta temps for exact register allocation.
 */
#pragma intrinsic(abs)

typedef struct Ent {
    unsigned char p00[0x200];
    int f200;
    int p204;
    int f208;
    unsigned char p20c[0x3C];
    int f248;
    int f24c;
    int f250;
    unsigned char p254[0x40];
    int f294;
    unsigned char p298[0x1E];
    short f2b6;
    unsigned char p2b8[8];
    short f2c0;
    short f2c2;
    unsigned char p2c4[0x37];
    unsigned char f2fb;
} Ent;

typedef struct Proj {
    short v0;
    short p2;
    short v4;
    short p6;
} Proj;

typedef struct OutEnt {
    int f0;
    int f4;
    int f8;
    int fc;
} OutEnt;

extern Ent *g_00a30b5c[41];
extern int g_00a5c204;
extern Proj *g_00a5c200;
extern int g_00a5c220;
extern OutEnt g_00a5c000[];
extern int __fastcall fn_41ae40(int x);

int __fastcall t_41ea50(Ent *self, int ax, int ay)
{
    int f;
    int rself;
    int axv;
    int i;
    int hasBit;
    Ent *t;
    int tb;

    axv = ax;
    f = self->f250;
    if (f & 0x10000) return 0;
    if (f & 0x1000) return 0;
    if (f & 0x800000) return 0;

    rself = (unsigned char)self->f2fb;
    for (i = 0; i < 41; i++) {
        int sx, sy, rad, d, q, rr, range;
        unsigned int idx;
        int fx, tmp;

        t = g_00a30b5c[i];
        if (!t) continue;

        hasBit = self->f248 & 1;
        if (hasBit == 0) {
            tb = t->f248;
            if (tb & 1) goto tail;
        }
        tb = t->f248;
        if (tb & 0x12000000) continue;
        if (t->f294 & 0x40000000) {
            if (t->f2c2 <= 0) continue;
        }
tail:
        if (hasBit != 0) {
            if (tb & 0x80000000) continue;
        }
        if (t == self) continue;
        if (t->f250 & 0x13000) continue;

        d = (int)self->f2b6 - (int)t->f2b6;
        d = abs(d);
        if (d > (int)self->f2c0) continue;

        {
            int t200 = t->f200;
            int t208 = t->f208;
            rad = (unsigned char)t->f2fb;
            rad += rself;
            sy = (t200 >> 8) - axv;
            sx = (t208 >> 8) - ay;
        }

        if (abs(sy) > rad) continue;
        if (abs(sx) > rad) continue;

        q = sy * sy + sx * sx;
        if (q <= 0) continue;
        rr = rad * rad;
        if (q > rr) continue;

        if (g_00a5c204 <= 0) return 1;

        if (hasBit == 0 && (tb & 1))
            self->f24c |= 0x02000000;
        else
            self->f24c |= 0x04000000;

        range = fn_41ae40(q);
        tmp = sy * (int)g_00a5c200->v4 - sx * (int)g_00a5c200->v0;
        sx = (sx << 10) / range;
        fx = ((-sy) << 10) / range;
        if (tmp > 0) {
            idx = (unsigned int)g_00a5c220;
            g_00a5c000[idx].f0 = -sx;
            fx = -fx;
        } else {
            idx = (unsigned int)g_00a5c220;
            g_00a5c000[idx].f0 = sx;
        }
        g_00a5c000[idx].f8 = fx;
        g_00a5c220++;
    }
    return 0;
}
