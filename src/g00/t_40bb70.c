/* PORT NOTES r_40bb70: per-frame map-object refresh.
 * slots[48] @0x30, per-slot flag bytes @0xf0 (2 bytes each).
 * if (m248 & 1): gated copy path using global mode g_00a68fc2; else simple copy.
 * Then services the pending action byte at 0x30a.
 */
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

typedef struct Actor { u8 pad[0x46]; u8 kind; } Actor;

typedef struct Tile {
    u32 pad0;
    Actor *actor;
    u8 pad08[0x40 - 0x08];
    u16 t40, t42, t44, pad46, t48, t4a, t4c;
} Tile;

typedef struct MapObj {
    u8 pad00[0x0c];
    u32 m0c, m10;
    u8 pad14[0x20 - 0x14];
    Tile *m20;
    u8 pad24[0x28 - 0x24];
    u32 m28;
    u8 pad2c[0x30 - 0x2c];
    Tile *slots[48];        /* 0x30 */
    short flags[48];        /* 0xf0 : 48 slots x 2 bytes */
    u8 pad150[0x248 - 0x150];
    u32 m248;
    u8 pad24c[0x294 - 0x24c];
    u32 m294, m298;
    u8 pad29c[0x2c0 - 0x29c];
    s16 m2c0;
    u8 pad2c2[0x2d2 - 0x2c2];
    u16 m2d2, m2d4;
    u8 pad2d6[0x305 - 0x2d6];
    u8 m305;
    u8 pad306[2];
    u8 m308, m309, m30a, m30b;
    u8 pad30c[0x32c - 0x30c];
    u32 m32c, m330, m334;
} MapObj;

extern short g_00a68fc2;
extern int g_004c63c8;
extern void __fastcall fn_42afe0(void);
extern void __fastcall fn_40a590(MapObj *p);

void __fastcall t_40bb70(MapObj *p)
{
    Tile **sp;
    short *fp;
    Tile *t;
    int n;
    short gv;

    if (p->m20 == 0)
        return;
    if (p->m309 == 0x49 && p->m308 == 0x49)
        return;
    if ((p->m248 & 1) && g_00a68fc2 == 3)
        fn_42afe0();

    p->m2d4 = 0;
    p->m2d2 = 0;
    p->m0c = 0;
    p->m10 = 0;
    p->m248 &= ~0x300u;

    {
        short *q = &p->flags[p->m20->actor->kind - 1];
        *q &= 0xFFFD;
    }

    if (p->m248 & 1) {
        fp = p->flags;
        sp = p->slots;
        n = 0x30;
        do {
            gv = g_00a68fc2;
            if (p->m2c0 > 0x32 || gv == 1) {
                t = *sp;
                if (t != 0 && t != p->m20) {
                    if ((gv == 2 && p->m30a == 0x35) ||
                        (gv == 3 && p->m309 == 0 &&
                         p->m305 != 0x12 && p->m305 != 0x10) ||
                        (*fp & 0x20)) {
                        t->t40 = t->t48;
                        t->t42 = t->t4a;
                        t->t44 = t->t4c;
                    }
                }
            }
            *fp &= 0xFFDF;
            sp++;
            fp++;
        } while (--n);
    } else {
        fp = p->flags;
        sp = p->slots;
        n = 0x30;
        do {
            t = *sp;
            if (t != 0 && t != p->m20 && (*fp & 0x20)) {
                t->t40 = t->t48;
                t->t42 = t->t4a;
                t->t44 = t->t4c;
            }
            *fp &= 0xFFDF;
            sp++;
            fp++;
        } while (--n);
    }

    if (p->m30a != 0) {
        if (p->m248 & 1)
            g_004c63c8 = 0;
        p->m32c = p->m334;
        if (p->m30a == 0x2A) {
            p->m30a = 0;
            fn_40a590(p);
        }
    }
    p->m30b = 0;
    p->m30a = 0;
    p->m28 = 0;
    p->m298 = p->m294 & ~0x20;
}
