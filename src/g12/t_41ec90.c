/*
 * probes/r_41ec90/cand.c -- reconstruction of 0x0041ec90
 */
#include <stdlib.h>

typedef struct Ent {
    unsigned char pad000[0x200];
    int           field200;
    unsigned char pad204[4];
    int           field208;
    unsigned char pad20C[0x248 - 0x20C];
    unsigned int  field248;
    unsigned int  field24C;
    unsigned int  field250;
    unsigned char pad254[0x294 - 0x254];
    unsigned int  field294;
    unsigned char pad298[0x2B6 - 0x298];
    short         field2B6;
    unsigned char pad2B8[0x2C0 - 0x2B8];
    short         field2C0;
    short         field2C2;
    unsigned char pad2C4[0x2FB - 0x2C4];
    unsigned char field2FB;
} Ent;

extern Ent *g_00a30b5c[41];
extern struct { int x; int r0; int y; int r1; } g_00a5c000[];
extern short *g_00a5c200;
extern int g_00a5c204;
extern int g_00a5c220;

extern int __fastcall fn_41ae40(int x);

int __fastcall t_41ec90(Ent *self, int camX, int nearX, int camY)
{
    int i;
    Ent *e;
    unsigned int fl;
    int lo, dx, dy, rad, d2, d, cross, a, b;
    short *p;

    if (self == 0)
        return 0;

    for (i = 0; i < 41; i++) {
        e = g_00a30b5c[i];
        if (e == 0 || e == self) continue;
        fl = e->field248;
        if (fl & 0x12000000) continue;
        if ((e->field294 & 0x40000000) && e->field2C2 <= 0) continue;
        if (fl & 0x80000000) continue;
        if (e->field250 & 0x13000) continue;
        lo = e->field2B6;
        if (nearX - 0x28 > lo + e->field2C0) continue;
        if (nearX + 0x28 < lo) continue;
        rad = e->field2FB + 0x28;
        dx = (e->field200 >> 8) - camX;
        dy = (e->field208 >> 8) - camY;
        if (abs(dx) > rad || abs(dy) > rad) continue;
        d2 = dx * dx + dy * dy;
        if (d2 <= 0 || d2 > rad * rad) continue;
        if (g_00a5c204 <= 0)
            return 1;
        d = fn_41ae40(d2);
        p = g_00a5c200;
        cross = dx * p[2] - dy * p[0];
        if (cross > 0 || cross <= 0) {
            a = (dy * 4) / d;
            b = (-dx * 4) / d;
        }
        if (cross > 0) {
            g_00a5c000[g_00a5c220].x = a;
            g_00a5c000[g_00a5c220].y = b;
        } else {
            g_00a5c000[g_00a5c220].x = -a;
            g_00a5c000[g_00a5c220].y = -b;
        }
        g_00a5c220++;
    }
    return 0;
}
