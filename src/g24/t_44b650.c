#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
 * src/g24/t_44b650.c -- Clean C reconstruction of 0x0044b650 (TU 24, GAME).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044b650..0x0044ba80 (1072 B code / 1072 B span, 35 relocs).
 * - Semantics: Projects an entity shadow/ribbon quad (POLY_FT4) using entity corner
 *   world positions, heading sin/cos rotation, RotMatrix (fn_458650), matrix multiply
 *   (fn_458810), and 4-vertex perspective projection (fn_458de0) into the ordering table.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>

typedef struct POLY_FT4 {
    unsigned int tag;
    unsigned char r0, g0, b0, code;
    short x0, y0; unsigned char u0, v0; unsigned short clut;
    short x1, y1; unsigned char u1, v1; unsigned short tpage;
    short x2, y2; unsigned char u2, v2; unsigned short pad1e;
    short x3, y3; unsigned char u3, v3; unsigned short pad26;
} POLY_FT4;

typedef struct SVector { short x, y, z, pad; } SVector;
typedef struct Vec3i { int x, y, z, w; } Vec3i;
typedef struct Matrix3x4 { short m[3][3]; short pad; int t[3]; } Matrix3x4;
typedef struct Foo { short f0; short pad2; short f4; short f6; int f8; char padC[0x34-0x0C]; short f34; short pad36; short f38; short pad3a; short f3c; short f3e; int f40; int f44; } Foo;
typedef struct T458630 { char pad0[0x14]; int field14; int field18; int field1c; } T458630;
typedef struct ValueOwner { char pad00[0x20]; int field20; char pad24[0x60-0x24]; void *field60; char pad64[0x200-0x64]; int field200; char pad204[4]; int field208; } ValueOwner;
typedef struct Obj410eb0 { char pad0[0x30]; void *slots[1]; } Obj410eb0;
typedef struct RenderTarget { char pad0[0x03]; unsigned char b3; int f4; union { int f8; struct { short pad8; short f0a; } w; } u8; short f0c; char pad0e[0x02]; short f10; } RenderTarget;
typedef struct Holder { char pad0[0x18]; RenderTarget *rt; } Holder;
typedef struct CamObj { char pad0[0x10]; short f10; short f12; short f14; short f16; char pad18[0x14]; int f2c; char pad30[0x08]; Holder *holder; } CamObj;
typedef struct CamNode { char pad0[0x04]; CamObj *obj; char pad8[0x0c]; short f14; short f16; } CamNode;
typedef struct RenderPkt { char pad0[0x04]; union { int f4; struct { unsigned char b4, b5, b6, b7; } bytes; } u4; char pad8[0x04]; int f0c; char pad10[0x04]; int f14; char pad18[0x04]; short f1c; char pad1e[0x06]; short f24; } RenderPkt;
typedef struct InputArg { unsigned int flags; char pad4[0x04]; short f8; short fa; } InputArg;
typedef struct Ent44b650 {
    char pad0[0x2c]; void *slots[4];
    char pad3c[0x1c4]; int f200; char pad204[0x04]; int f208;
    char pad20c[0x3c]; unsigned int f248;
    char pad24c[0x0c]; int f258;
    char pad25c[0x38]; unsigned int f294;
    char pad298[0x04]; short f29c; short f29e;
    char pad2a0[0x08]; short f2a8;
    char pad2aa[0x0c]; short f2b6;
    char pad2b8[0x10]; short f2c8; short f2ca;
    char pad2cc[0x30]; unsigned char f2fc; unsigned char f2fd; unsigned char f2fe; unsigned char f2ff;
    char pad300[0x04]; unsigned char f304;
} Ent44b650;

extern CamNode *g_00a319fc;
extern POLY_FT4 *g_00a2d7cc;
extern int g_00a2d7e4;
extern unsigned char g_00a5c680[];
extern void __fastcall fn_40c380(void *ecx, void *edx, int *out);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern void *__fastcall fn_410eb0(Obj410eb0 *obj, int idx1, int idx2, int delta);
extern short __fastcall fn_41ad00(ValueOwner *owner);
extern void __fastcall fn_454d20(int *dst, void *src);
extern void __fastcall fn_4585e0(Foo *p);
extern void __fastcall fn_458630(T458630 *p);
extern void __fastcall fn_458650(void *dst, void *src);
extern void *__fastcall fn_458810(void *m0, void *m1, void *m2);
extern int __fastcall fn_458de0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7, void *a8, void *a9, void *a10);
extern void __fastcall fn_459280(void *ecx, void *edx, void *out);

void __fastcall t_44b650(Ent44b650 *self, InputArg *arg2, int *arg3)
{
    SVector v0; SVector v1; SVector v2; SVector v3;
    Vec3i p48; Vec3i p58;
    Matrix3x4 rotMat;
    void *p24;
    void *p20;
    CamObj *cam;
    RenderTarget *rt;
    CamNode *node;
    int cosv;
    int out10;
    void *res;
    int sinv;
    int x1, x2, y1, y2;
    short halfH;
    int proj;
    int angle;

    node = g_00a319fc;
    if (node == 0) return;
    if (self->f2fc == 0) return;
    if (self->f2fd == 0) return;
    if (self->f2fe == 0) return;
    if (self->f2ff == 0) return;
    res = fn_410eb0((Obj410eb0 *)self, self->f2fc - 1, self->f2fe - 1, 0);
    if (res == 0) return;
    if (res == self->slots[self->f2fc]) {
        fn_40c380(self, self->slots[self->f2fc], &p58.x);
        fn_40c380(self, self->slots[self->f2ff], &p48.x);
    } else {
        fn_40c380(self, self->slots[self->f2fe], &p58.x);
        fn_40c380(self, self->slots[self->f2fd], &p48.x);
    }
    angle = (short)fn_41ad00((ValueOwner *)self);
    sinv = (short)fn_40cff0(angle);
    cosv = (short)fn_40d010(angle);
    y1 = cosv * p48.x - sinv * p48.z;
    y2 = cosv * p58.x - sinv * p58.z;
    x1 = cosv * p58.z + sinv * p58.x;
    x2 = cosv * p48.z + sinv * p48.x;
    y1 >>= 14; y2 >>= 14; x1 >>= 14; x2 >>= 14;
    halfH = self->f2ca;
    v3.x = v1.x = 0; v2.x = v0.x = 0;
    if (x1 > x2) {
        v1.z = v0.z = (short)(x1 + halfH);
        v3.z = v2.z = (short)(x2 - halfH);
    } else {
        v1.z = v0.z = (short)(x2 + halfH);
        v3.z = v2.z = (short)(x1 - halfH);
    }
    if (y2 > y1) {
        v1.y = v3.y = (short)(y2 + self->f2c8);
        v0.y = v2.y = (short)(y1 - self->f2c8);
    } else {
        v1.y = v3.y = (short)(y1 + self->f2c8);
        v0.y = v2.y = (short)(y2 - self->f2c8);
    }
    cam = node->obj;
    if (cam == 0) return;
    rt = cam->holder->rt;
    if (rt == 0) return;
    cam->f12 = -self->f2b6;
    if (self->f304 == 0) {
        cam->f10 = (short)(-self->f29c);
        cam->f14 = self->f29e;
    } else {
        cam->f10 = (short)(-(self->f200 >> 8));
        cam->f14 = (short)(self->f208 >> 8);
        if ((self->f294 & 0x1000) == 0 && (self->f248 & 0x20) == 0) {
            if (arg2->flags & 0x4000) { short v = arg2->f8; if (self->f2b6 >= v) cam->f12 = (short)(-v); }
            if (arg2->flags & 0x1000) { short v = arg2->fa; if (self->f2b6 >= v) cam->f12 = (short)(-v); }
        } else {
            if (arg2->flags & 0x4000) { short v = arg2->f8; if (self->f2a8 >= v) cam->f12 = (short)(-v); }
            if (arg2->flags & 0x1000) { short v = arg2->fa; if (self->f2a8 >= v) cam->f12 = (short)(-v); }
        }
    }
    node->f16 = 0x400;
    { short adj; adj = (short)fn_41ad00((ValueOwner *)self); adj >>= 4; node->f16 = (short)(node->f16 - adj); }
    fn_458650(&node->f14, &rotMat);
    fn_4585e0((Foo *)g_00a5c680);
    fn_458630((T458630 *)g_00a5c680);
    fn_459280(&cam->f10, &cam->f2c, &p20);
    cam = (CamObj *)((char *)cam + 0x18);
    fn_458810(g_00a5c680, &rotMat, cam);
    fn_4585e0((Foo *)cam);
    fn_458630((T458630 *)cam);
    proj = fn_458de0(
        &v3, &v2, &v1, &v0,
        (void *)((unsigned char *)g_00a2d7cc + 0x08), (void *)((unsigned char *)g_00a2d7cc + 0x10),
        (void *)((unsigned char *)g_00a2d7cc + 0x18), (void *)((unsigned char *)g_00a2d7cc + 0x20),
        (void *)&p20, (void *)&out10, (void *)&p24
    );
    if (proj <= 0) return;
    if (g_00a2d7e4 == 0x310) return;
    if (out10 < 0) out10 = 0;
    if (out10 > 0x7ff) out10 = 0x7ff;
    ((RenderPkt *)g_00a2d7cc)->u4.bytes.b7 = 0x2c;
    rt->u8.w.f0a = (short)((rt->u8.w.f0a & 0x1f) | 0x40);
    ((RenderPkt *)g_00a2d7cc)->u4.f4 = self->f258;
    ((RenderPkt *)g_00a2d7cc)->u4.bytes.b7 = rt->b3;
    ((RenderPkt *)g_00a2d7cc)->f0c = rt->f4;
    ((RenderPkt *)g_00a2d7cc)->f14 = rt->u8.f8;
    ((RenderPkt *)g_00a2d7cc)->f1c = rt->f0c;
    ((RenderPkt *)g_00a2d7cc)->f24 = rt->f10;
    fn_454d20(arg3 + out10, g_00a2d7cc);
    g_00a2d7cc = (POLY_FT4 *)((unsigned char *)g_00a2d7cc + 0x28);
    g_00a2d7e4++;
}
