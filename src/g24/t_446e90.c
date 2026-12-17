/*
 * PORT NOTES:
 * - PC.EXE 0x00446e90, TU 24. __fastcall(world, node) + one stack arg (state), ret 4.
 * - Builds an 8-entry colour ramp from the base colour, then walks the node tree
 *   with an explicit pending stack (outer pop loop + inner sibling do-while),
 *   culling by a tint mask and rendering through fn_446150 / fn_446530 / fn_446770.
 * - world+0xec is the traversal base pointer while world+0xee starts the tint
 *   table, so that region is modelled as one union.
 * - Stack layout: scalars 0x10..0x34, colors[8] 0x38, pending 0x58, verts 0x98.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Vtx { short x, y, z, pad; } Vtx;

typedef struct Quad {
    u8 pad0[6];
    u8 base;      /* 0x06 */
    u8 count;     /* 0x07 */
} Quad;

typedef struct Obj {
    u8 count0;    /* 0x00 */
    u8 count1;    /* 0x01 */
    u8 pad2[6];
    Quad *quads;  /* 0x08 */
} Obj;

typedef struct Node {
    u8 pad0[4];
    struct Node *sibling;  /* 0x04 */
    u8 pad8[4];
    struct Node *child;    /* 0x0c */
    u8 pad10[0x28];
    Obj *obj;              /* 0x38 */
    u8 pad3c[0xa];
    u8 kind;               /* 0x46 */
} Node;

typedef struct World {
    u8 pad0[0x20];
    Node *root;            /* 0x20 */
    u8 pad24[0xc8];
    union {
        Node *base;        /* 0xec */
        struct {
            u16 pad_ec;
            short entry[0xad];  /* 0xee */
        } tint;
    } u;
    u32 flag248;           /* 0x248 */
    u32 flag24c;           /* 0x24c */
    u8 pad250[4];
    int color;             /* 0x254 */
} World;

extern u32 g_00a2d7e0;
extern u32 g_00a2d7e4;

extern int __fastcall fn_446b30(World *w, Node *n, int color, int *out);
extern void __fastcall fn_446150(World *w, Obj *o, Node *n, Vtx *out);
extern void __fastcall fn_446530(Obj *o, Vtx *v, int state, u32 *colors,
                                 int blend, int shift);
extern void __fastcall fn_446770(Obj *o, Vtx *v, int state, u32 *colors,
                                 int blend, int shift);

void __fastcall t_446e90(World *world, Node *node, int state)
{
    int i, j;
    int r, out, b, g;
    int rr, gg, bb;
    u8 *cache;
    Obj *obj;
    int tint;
    int mask;
    int blend;
    Quad *q;
    int *p;
    short *d;
    short *s;
    int k;
    u32 colors[8];
    Node *pending[16];
    Vtx verts[0x51];
    Node **sp;

    out = 0;
    mask = 0;
    cache = 0;
    if (world->u.base != 0) {
        obj = world->u.base->obj;
        if (obj != 0)
            cache = (u8 *)obj->quads;
    }

    colors[0] = fn_446b30(world, node, world->color, &out);
    if (state == 0)
        return;

    rr = r = colors[0] & 0xff;
    gg = g = colors[0] & 0xff00;
    bb = b = colors[0] & 0xff0000;
    i = 7;
    p = (int *)&colors[1];
    j = 7;
    do {
        rr += r;
        gg += g;
        bb += b;
        *p++ = ((gg / 8) & 0xff00) + rr / 8 + ((bb / 8) & 0xff0000);
        i--;
    } while (--j);

    if (world->root != node)
        mask = world->u.tint.entry[node->kind] & 0x1f00;

    /* outer traversal: pop one pending node, walk its sibling chain */
    for (;;) {
        if (i != 0)
            node = pending[--i];
        sp = &pending[i];
        do {
            obj = node->obj;
            if (node == world->u.base) {
                if (node->child) {
                    *sp = node->child;
                    i++;
                    sp++;
                }
                goto next;
            }
            tint = node->kind ? world->u.tint.entry[node->kind] : 0x81;
            if (mask == 0) {
                if ((tint & 0x1f00) == 0)
                    goto draw;
            }
            if (mask == 0 || (tint & mask) == 0)
                goto skip;
        draw:
            if (tint & 0x2000)
                goto skip;
            if ((tint & 0x80) == 0)
                goto skip;
            if ((tint & 1) == 0)
                goto skip;
            if (tint & 0x10) {
                world->u.tint.entry[node->kind] |= 0x2000;
                world->u.tint.entry[node->kind] &= ~0x10;
            }
            fn_446150(world, obj, node, verts);
            if (cache != 0 && node->kind != 0 && obj->quads != 0) {
                q = obj->quads;
                d = (short *)(cache + q->base * 8);
                s = (short *)verts;
                for (k = 0; k < q->count; k++, d += 4, s += 4) {
                    d[0] = s[0];
                    d[1] = s[1];
                    d[2] = s[2];
                }
            }
            blend = 0;
            if (world->flag24c & 0x20000000)
                blend = 1;
            if (world->flag248 & 0x2000000)
                blend = 1;
            if (tint & 0x1f00)
                blend = 0;
            if (g_00a2d7e0 + obj->count0 < 0x280)
                fn_446530(obj, verts, state, colors, blend, 2);
            if (g_00a2d7e4 + obj->count1 < 0x310)
                fn_446770(obj, verts, state, colors, blend, 2);
        skip:
            if (node->child) {
                *sp = node->child;
                i++;
                sp++;
            }
        next:
            node = node->sibling;
        } while (node != 0);
        if (i == 0)
            break;
    }
}
