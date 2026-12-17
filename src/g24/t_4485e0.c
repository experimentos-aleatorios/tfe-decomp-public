#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * - Fastcall entity/primitive renderer, PC.EXE VA 0x004485e0.
 * - Scalar locals (idx/out2/self/p1c) are kept separate from the vector
 *   buffers so the self pointer is not aliased by the primitive stores.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short i16;
typedef int i32;

typedef struct SVector { i16 x, y, z, pad; } SVector;
typedef struct Param4412f0 { u32 flags; i16 field4; i16 pad6; i16 field8; i16 fieldA; } Param4412f0;

typedef union PrimWord { i32 w; struct { u8 b0, b1, b2, b3; } b; } PrimWord;
typedef struct PrimBuf {
    u32 tag;
    PrimWord f4;
    char pad8[4];
    PrimWord fc;
    char pad10[4];
    i32 f14;
    char pad18[4];
    i16 f1c;
    char pad1e[6];
    i16 f24;
    char pad26[2];
} PrimBuf;

typedef struct Foo {
    i16 f0; i16 pad2; i16 f4; i16 f6; i32 f8;
    char padC[0x34 - 0x0C];
    i16 f34; i16 pad36; i16 f38; i16 pad3a; i16 f3c; i16 pad3e;
    i32 f40; i32 f44;
} Foo;

typedef struct Outer { char pad0[8]; void *handler; } Outer;
typedef struct Handler { void **table; char pad4[0x1a]; i16 angle; u8 count; char pad21[3]; } Handler;
typedef struct Self { Outer *outer; char pad4[0x1c]; void *f20; } Self;

typedef struct Entity {
    char pad0[3];
    unsigned char f3;       /* +0x03 */
    int f4;                 /* +0x04 */
    union {
        int f8;             /* +0x08 */
        struct { short f8lo; unsigned short fa; } w;
    } u;
    short fc;               /* +0x0c */
    short pad0e;            /* +0x0e */
    short f10;              /* +0x10 */
} Entity;

typedef struct Holder { char pad0[0x18]; Entity *entity; } Holder;
typedef struct B4485 {
    char pad0[0x10]; i16 f10, f12, f14; char pad16[2]; char f18[0x14]; i32 f2c; char pad30[8]; Holder *holder;
} B4485;
typedef struct A1 { char pad0[4]; B4485 *next; } A1;

typedef struct Mat4485e0 { char b[0x20]; } Mat4485e0;

extern A1 *g_00a319fc;
extern PrimBuf *g_00a2d7cc;
extern i32 g_00a2d7e4;
extern void **g_00a2d7ec;
extern i16 g_00a5c66a;
extern Foo g_00a5c680;

extern void __fastcall fn_40c600(i32 handle, SVector *out);
extern i32 __fastcall fn_4412f0(void *obj, i32 x, i32 y, Param4412f0 *out);
extern void __fastcall fn_4585e0(Foo *p);
extern void __fastcall fn_458630(void *p);
extern void __fastcall fn_458650(SVector *v, Mat4485e0 *m);
extern void *__fastcall fn_458810(void *m0, Mat4485e0 *m1, void *m2);
extern i32 __fastcall fn_458de0(void *va, void *vb, void *v1, void *v2, short *out1, short *out2, short *out3, short *out4, void *unused5, i32 *out5, i32 *out6);
extern void __fastcall fn_454d20(void **table, PrimBuf *p);
extern i32 __fastcall fn_459280(SVector *in, i32 *out, i32 *out2);

void __fastcall t_4485e0(Self *self)
{
    i32 idx;                /* [esp+0x10] */
    i32 out2;               /* [esp+0x14] */
    Self *ls;               /* [esp+0x18] */
    i32 p1c;                /* [esp+0x1c] */
    SVector prim;           /* [esp+0x20] */
    SVector probe;          /* [esp+0x28] */
    SVector v0, v1, v2, v3;  /* [esp+0x30] */
    Param4412f0 out;        /* [esp+0x50] */
    Mat4485e0 mat;          /* [esp+0x60] */

    A1 *a1;
    B4485 *b;
    Holder *holder;
    Entity *e;
    Handler *h;
    i32 handle;
    SVector *fp;

    h = self->outer->handler;
    a1 = g_00a319fc;
    ls = self;
    if (!a1) return;
    if (!h->count) return;
    handle = (i32)h->table[(i32)h->count - 1];
    if (!handle) return;
    fn_40c600(handle, &prim);
    b = a1->next;
    if (!b) return;
    holder = b->holder;
    e = holder->entity;
    if (!e) return;

    v1.x = 0;
    v3.x = 0;
    v0.x = 0;
    v2.x = 0;
    v1.z = v0.z = h->angle;
    v3.z = v2.z = -h->angle;
    v1.y = v3.y = h->angle;
    v0.y = v2.y = -h->angle;

    fp = (SVector *)&b->f10;
    fp->x = prim.x;
    b->f12 = (i16)(prim.y - 0x10);
    b->f14 = prim.z;
    if (!fn_4412f0(0, -(i32)prim.x, (i32)prim.z, &out)) return;

    if ((out.flags & 0x4000) && -(i32)prim.y > (i32)out.field8)
        b->f12 = (i16)(-(i32)out.field8 - 0x10);
    if ((out.flags & 0x1000) && -(i32)prim.y > (i32)out.fieldA)
        b->f12 = (i16)(-(i32)out.fieldA - 0x10);

    probe.x = 0;
    probe.z = 0xc00;
    probe.y = (i16)(0x400 - g_00a5c66a);
    fn_458650(&probe, &mat);
    fn_4585e0(&g_00a5c680);
    fn_458630(&g_00a5c680);
    fn_459280(fp, &b->f2c, &out2);
    fn_458810(&g_00a5c680, &mat, (void *)((char *)b + 0x18));
    fn_4585e0((Foo *)((char *)b + 0x18));
    fn_458630((void *)((char *)b + 0x18));

    if (fn_458de0(&v3, &v2, &v1, &v0,
                   (short *)((char *)g_00a2d7cc + 8),
                   (short *)((char *)g_00a2d7cc + 0x10),
                   (short *)((char *)g_00a2d7cc + 0x18),
                   (short *)((char *)g_00a2d7cc + 0x20),
                   &out2, &idx, &p1c) <= 0 || g_00a2d7e4 == 0x310) return;
    if (idx < 0) idx = 0;
    if (idx > 0x7ff) idx = 0x7ff;

    g_00a2d7cc->f4.b.b3 = 0x2c;
    e->u.w.fa = (unsigned short)((e->u.w.fa & 0x1f) | 0x40);
    g_00a2d7cc->f4.w = (i32)ls->f20;
    g_00a2d7cc->f4.b.b3 = e->f3;
    g_00a2d7cc->fc.w = e->f4;
    g_00a2d7cc->f14 = e->u.f8;
    g_00a2d7cc->f1c = e->fc;
    g_00a2d7cc->f24 = e->f10;
    fn_454d20((void **)((char *)g_00a2d7ec + idx * 4), g_00a2d7cc);
    g_00a2d7cc = (PrimBuf *)((char *)g_00a2d7cc + 0x28);
    g_00a2d7e4++;
}
