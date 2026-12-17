/*
 * src/g11/t_415c60.c -- Clean C reconstruction of 0x00415c60
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00415c60..0x00415e50 (496 B span, TU 11, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

/*
 * probes/r_415c60/cand.c -- reconstruction of 0x00415c60
 */

#include <stdlib.h>

typedef struct GameObj {
    int field0;                  /* 0x00 */
    char pad04[8];               /* 0x04 */
    short posX;                  /* 0x0c */
    short posY;                  /* 0x0e */
    short posZ;                  /* 0x10 */
    char pad12[0x12];            /* 0x12 */
    unsigned char flags24;       /* 0x24 */
    char pad25[3];               /* 0x25 */
    unsigned int flags28;        /* 0x28 */
    unsigned char flags2c;       /* 0x2c */
    char pad2d;                  /* 0x2d */
    unsigned char gx;            /* 0x2e */
    unsigned char gy;            /* 0x2f */
    char pad30[0x200 - 0x30];    /* 0x30 */
    int worldX;                  /* 0x200 */
    int worldZ;                  /* 0x204 */
    int worldY;                  /* 0x208 */
    char pad20c[0x2ea - 0x20c];  /* 0x20c */
    unsigned char bx0;           /* 0x2ea */
    unsigned char bx1;           /* 0x2eb */
    char pad2ec[0x305 - 0x2ec];  /* 0x2ec */
    unsigned char mode;          /* 0x305 */
} GameObj;

extern GameObj *g_00a312e4[432];

extern int __fastcall fn_414b70(GameObj *obj);
extern int __fastcall fn_41ad00(GameObj *self);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_44bed0(int a, int b, int c, int d);

int __fastcall t_415c60(GameObj *self)
{
    int xlo = self->bx0 - 1;
    int ylo = self->bx1 - 1;
    int xhi = self->bx0 + 1;
    int yhi = self->bx1 + 1;
    int x0 = self->worldX >> 8;
    int z0 = self->worldZ >> 4;
    int y0 = self->worldY >> 8;
    GameObj **slot;
    GameObj *best;
    int bestDist;

    if (self->mode != 0 && self->mode != 1)
        return 0;

    best = 0;
    bestDist = 0x7fffffff;
    for (slot = g_00a312e4; (int)slot < (int)(g_00a312e4 + 432); slot++) {
        GameObj *o = *slot;
        int dx, dy, dz, dist, ang, ad;

        if (o == 0)
            continue;
        if ((o->flags2c & 1) == 0)
            continue;
        if ((o->flags24 & 8) == 0)
            continue;
        o->flags2c &= 0x7f;
        if (o->gx < xlo)
            continue;
        if (o->gx > xhi)
            continue;
        if (o->gy < ylo)
            continue;
        if (o->gy > yhi)
            continue;
        if (o->field0 == 0)
            continue;

        dx = x0 - o->posX;
        dz = z0 - o->posY;
        dy = y0 - o->posZ;
        dist = dx * dx + dy * dy;
        if (dist > 0xfe01)
            continue;
        if (abs(dz) > 200)
            continue;

        ad = fn_41ad00(self);
        ang = (fn_41ae90(dx, dy) - 0x800) << 4;
        if (fn_44bed0(ad, ang, 0xfa4, dist) == 0)
            continue;

        if (o->flags2c & 4) {
            if ((o->flags2c & 8) == 0 && (o->flags28 & 0x100) != 0 &&
                (o->flags28 & 0xf0) != 0xf0) {
                if (fn_414b70(o))
                    continue;
            }
        } else {
            if ((o->flags28 & 0x100) == 0) {
                if (fn_414b70(o))
                    continue;
            }
        }

        if (dist < bestDist) {
            best = o;
            bestDist = dist;
        }
    }

    if (best != 0) {
        best->flags2c |= 0x80;
        return 1;
    }
    return 0;
}
