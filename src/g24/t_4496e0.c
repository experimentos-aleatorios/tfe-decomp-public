#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/*
 * probes/r_4496e0/cand.c -- reconstruction of 0x004496e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004496e0..0x004496e0+368 (TU 24, GAME), MSVC 5.0 SP3 /Gr /O2.
 * - Semantics: for each of four link slots, copy the referenced actor's position
 *   into globals, apply link deltas, run two helpers, then restore the saved values.
 * - BREAKTHROUGH: the early `push 0x4000` is not a fn_446e90 argument; it is the
 *   third stack argument of fn_44e920 (sc, o, table, 0, 0x4000).  fn_446e90
 *   takes only (sc, o, g_00a2d7ec).  This keeps ESP balanced on both branches.
 */

typedef struct Pos {
    unsigned char pad00[0x10];
    short x;                       /* 0x10 */
    short y;                       /* 0x12 */
    short z;                       /* 0x14 */
    unsigned char pad16[0x40 - 0x16];
    short rx;                      /* 0x40 */
    short ry;                      /* 0x42 */
    short rz;                      /* 0x44 */
} Pos;

typedef struct Link {
    unsigned char flags;           /* 0x00 */
    unsigned char objIndex;        /* 0x01 */
    short anim;                    /* 0x02 */
    short sx;                      /* 0x04 */
    short sy;                      /* 0x06 */
    short sz;                      /* 0x08 */
    short pad0a;
    int px;                        /* 0x0c */
    int py;                        /* 0x10 */
    int pz;                        /* 0x14 */
    unsigned char pad18[0xc];
} Link;                            /* sizeof == 0x24 */

typedef struct AnimRec {
    unsigned char pad0[4];
    unsigned int state;            /* 0x04 */
    unsigned char pad1[28];
} AnimRec;                         /* sizeof == 0x24 */

typedef struct Scene {
    unsigned char pad00[0x2c];
    Pos *act[64];                  /* 0x2c */
    unsigned char pad12c[0x150 - 0x12c];
    Link link[4];                  /* 0x150 */
    unsigned char pad1e0[0x24c - 0x1e0];
    unsigned short flags;          /* 0x24c */
} Scene;

extern int g_00a2d710;
extern int g_00a2d714;
extern int g_00a2d718;
extern int g_00a2d640;
extern int g_00a2d644;
extern int g_00a2d648;
extern int g_00a2d7ec;
extern AnimRec *g_00a2fa00;
extern char g_00a5c680[];

extern void __fastcall fn_433510(Link *e);
extern void __fastcall fn_433780(Scene *sc, int mask, int flags);
extern void __fastcall fn_44e920(Scene *sc, Pos *o, char *tbl, int a);
extern void __fastcall fn_446e90(Scene *sc, Pos *o, int a);

void __fastcall t_4496e0(Scene *sc)
{
    int i;

    for (i = 0; i < 4; i++) {
        Link *e = &sc->link[i];
        Pos *o;

        if (e->objIndex == 0)
            continue;
        o = sc->act[e->objIndex];
        if (!(e->flags & 0x20))
            fn_433510(e);
        if (e->flags & 0x40)
            continue;
        if (!(g_00a2fa00[e->anim].state & 0x20000000))
            continue;

        g_00a2d710 = o->x;
        g_00a2d714 = o->y;
        g_00a2d718 = o->z;
        g_00a2d640 = o->rx;
        g_00a2d644 = o->ry;
        g_00a2d648 = o->rz;

        o->x = -(e->px >> 8);
        o->y = e->py >> 8;
        o->z = e->pz >> 8;
        o->rx = e->sx;
        o->ry = e->sy;
        o->rz = e->sz;

        fn_433780(sc, 0x100 << i, 0x4000);
        fn_44e920(sc, o, g_00a5c680, 0);
        if (!(sc->flags & 0x10))
            fn_446e90(sc, o, g_00a2d7ec);

        o->x = g_00a2d710;
        o->y = g_00a2d714;
        o->z = g_00a2d718;
        o->rx = g_00a2d640;
        o->ry = g_00a2d644;
        o->rz = g_00a2d648;
    }
}
