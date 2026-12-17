/*
 * t_410ff0 -- 0x00410ff0 (407 B)
 * PORT NOTES:
 *  - Target: PC.EXE VA 0x00410FF0..0x00411186 (TU 0, GAME).
 *  - Ground/collision probe: sample terrain at the actor's sub-pixel position,
 *    choose the floor/index word from the surface flags, install the terrain
 *    slot, then adjust the vertical sub-pixel offset from the ground offset.
 *  - BREAKTHROUGH: the four locals form one aggregate so the unused pad slot
 *    is kept; fn_40c380 receives &out.x and writes out.x/out.y, of which only
 *    out.y is consumed.
 *  - Callees: fn_4412f0 probe, fn_441290 attach, fn_40c380 offset, fn_410f90 init.
 */

typedef struct Point {
    int x;              /* +0x00 */
    int y;              /* +0x04 */
} Point;                /* sizeof 8 */

typedef struct CollisionInfo {
    int field_08;       /* +0x00  surface flags    */
    short field_0C;     /* +0x04  terrain slot     */
    short pad0E;        /* +0x06 */
    unsigned short field_10; /* +0x08  floor height      */
    unsigned short field_12; /* +0x0A  alternate height  */
    unsigned short field_14; /* +0x0C  index word 0      */
    unsigned short field_16; /* +0x0E  index word 1      */
} CollisionInfo;        /* sizeof 0x10 */

typedef struct ProbeLocals {
    Point out;          /* +0x00  fn_40c380 output   */
    Point pad;          /* +0x08  unused scratch     */
    CollisionInfo hit;  /* +0x10  probe result       */
    int tail;           /* +0x20  unused scratch     */
} ProbeLocals;          /* sizeof 0x24 */

typedef struct Actor {
    unsigned char pad0[0x20];
    void *field_20;             /* +0x20 */
    unsigned char pad24[0x0C];
    void *field_30[1];          /* +0x30 node table */
    unsigned char pad34[0x24];
    void *field_58;             /* +0x58 */
    unsigned char pad5C[0x1A4];
    int field_200;              /* +0x200 world x (sub-pixel) */
    int field_204;              /* +0x204 vertical offset     */
    int field_208;              /* +0x208 world y (sub-pixel) */
    unsigned char pad20C[0x3C];
    int field_248;              /* +0x248 state flags         */
    unsigned char pad24C[0x08];
    int field_254;              /* +0x254 terrain height      */
    unsigned char pad258[0x5E];
    short field_2B6;            /* +0x2B6 floor height        */
    unsigned char pad2B8[0x3A];
    unsigned char field_2F2;    /* +0x2F2 terrain set         */
} Actor;

typedef struct TerrainSet {
    short field_00;             /* +0x00 node slot */
    unsigned char pad02[0x0E];
} TerrainSet;                   /* sizeof 0x10 */

typedef struct ActorNode {
    void *field_00;             /* +0x00 */
    unsigned char pad04[0x1C];
} ActorNode;                    /* sizeof 0x20 */

extern TerrainSet g_00a362e2[];
extern int g_00a362a8[];
extern ActorNode g_00a30c00[];

extern int __fastcall fn_4412f0(Actor *self, int x, int y, CollisionInfo *out);
extern void __fastcall fn_441290(Actor *self, int idx);
extern void __fastcall fn_40c380(Actor *self, void *node, int *out);
extern void __fastcall fn_410f90(Actor *self);

int __fastcall t_410ff0(Actor *self, int parts)
{
    ProbeLocals l;
    int idx;
    void *node;
    int probe_result;

    probe_result = fn_4412f0(self, self->field_200 >> 8, self->field_208 >> 8, &l.hit);
    if (probe_result != 0)
        self->field_2B6 = 0;
    else
        goto fail;


    if (parts != 0) {
        if (l.hit.field_08 & 0x1000) {
            self->field_248 |= 0x10000;
            self->field_2B6 = l.hit.field_12;
            idx = l.hit.field_16;
        } else {
            self->field_248 &= ~0x10000;
            self->field_2B6 = l.hit.field_10;
            idx = l.hit.field_14;
        }
    } else {
        if (l.hit.field_08 & 0x4000) {
            self->field_248 &= ~0x10000;
            self->field_2B6 = l.hit.field_10;
            idx = l.hit.field_14;
        } else {
            self->field_248 |= 0x10000;
            self->field_2B6 = l.hit.field_12;
            idx = l.hit.field_16;
        }
    }

    self->field_254 = g_00a362a8[idx];
    self->field_204 = -self->field_2B6 * 16;
    fn_441290(self, l.hit.field_0C);

    if (!(self->field_248 & 1) && self->field_20 == 0) {
        self->field_20 = g_00a30c00[self->field_2F2].field_00;
        fn_410f90(self);
    }

    node = self->field_30[g_00a362e2[self->field_2F2].field_00];
    if (node != 0) {
        fn_40c380(self, node, &l.out.x);
        self->field_204 = -(((int)self->field_2B6 << 4) + l.out.y);
    }

    if ((self->field_248 & 0x20000000) && self->field_58 != 0) {
        fn_40c380(self, self->field_58, &l.out.x);
        self->field_204 = -0x200 - ((int)self->field_2B6 << 4) - l.out.y;
    }

    return 1;

fail:
    return 0;
}
