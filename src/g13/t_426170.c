#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

/* PORT NOTES:
 * Target: PC.EXE VA 0x00426170 (GAME / TU 13), 1296 B span.
 * Spark particle tick:
 *   - f40 counts sub-frames; every third call the 8-step animation counter
 *     f38 advances and f3c/f3e/f3a are updated (f3e clamped to 0..15).
 *   - f38 is packed into two colour bytes (a14, a18) and f36 comes from a table.
 *   - when the owning object is alive, the spark and its child are projected
 *     through g_00546b00.rmat; f20 becomes the negated angle between the projections.
 *   - the four quad corners are built from the clamped size h and emitted
 *     through fn_425880 (plus an optional fn_44dca0 when fn_418dd0() & 1).
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

typedef unsigned char  u8;
typedef unsigned short u16;
typedef short          s16;
typedef unsigned int   u32;

typedef struct SVector {
    s16 vx, vy, vz, pad;
} SVector;

typedef struct Mat3x3s {
    s16 m00, m01, m02;
    s16 m10, m11, m12;
    s16 m20, m21, m22;
} Mat3x3s;

/* render entity as consumed by fn_40c460 */
typedef struct Ent {
    u8  pad00[0x2c];
    int x, y, z;
} Ent;

typedef struct SubInfo {
    u8  pad00[0xc];
    s16 h;                  /* +0x0c */
} SubInfo;

/* object hanging off Parent->slots[] */
typedef struct Spark2 {
    Ent     *ent;           /* +0x00 */
    u8       pad04[0x28];
    SVector  sv2c;          /* +0x2c */
    u8       pad34[8];
    SubInfo *info;          /* +0x3c */
} Spark2;

/* owning world object */
typedef struct Parent {
    u8       pad00[0x20];
    int      f20;           /* +0x20 */
    u8       pad24[0xc];
    Spark2  *slots[48];     /* +0x30 .. +0xef */
    s16      words[172];    /* +0xf0 .. +0x247 */
    u32      flags;         /* +0x248 */
} Parent;

/* the spark itself */
typedef struct Spark {
    s16      f00;           /* +0x00 */
    u8       pad02[4];
    s16      f06;           /* +0x06 */
    Parent  *parent;        /* +0x08 */
    u8       pad0c[8];
    SVector  sv14;          /* +0x14 */
    s16      f1c;           /* +0x1c */
    s16      f1e;           /* +0x1e */
    s16      f20;           /* +0x20 */
    u8       pad22[0xa];
    SVector  sv2c;          /* +0x2c */
    s16      f34;           /* +0x34 */
    s16      f36;           /* +0x36 */
    s16      f38;           /* +0x38 */
    s16      f3a;           /* +0x3a */
    s16      f3c;           /* +0x3c */
    s16      f3e;           /* +0x3e */
    int      f40;           /* +0x40 */
    int      f44;           /* +0x44 */
} Spark;

typedef struct Corner {
    s16 x, y, z, w;
} Corner;

extern u32    *g_004b5c58;
extern s16     g_004c6558;
typedef struct GteRegs {
    u8      pad00[0x60];
    SVector v0;                /* +0x60 -> 0x00546b60 */
    u8      pad68[0x2e];
    SVector sxy[4];            /* +0x96 -> 0x00546b96 */
    u8      padb6[2];
    int     otz;               /* +0xb8 -> 0x00546bb8 */
    u8      padbc[0x1c];
    Mat3x3s rmat;              /* +0xd8 -> 0x00546bd8 */
    u8      padea[0x4e];
    int     tr_x;              /* +0x138 -> 0x00546c38 */
    int     tr_y;              /* +0x13c -> 0x00546c3c */
    int     tr_z;              /* +0x140 -> 0x00546c40 */
} GteRegs;
typedef struct Vec3i { int x, y, z; } Vec3i;
extern GteRegs g_00546b00;
extern Vec3i   g_005d9418;
extern s16     g_00a31b70[];
extern s16     g_00a5c66a;
extern u8      g_00a5c680[];
extern int     g_00a2d7ec;

extern void __fastcall fn_40c460(Ent *e, SVector *out);
extern int  __fastcall fn_418dd0(void);
extern int  __fastcall fn_41ae90(int dx, int dy);
extern void __fastcall fn_422d50(void *self);
extern void __fastcall fn_425880(SVector *a1, SVector *a2, SVector *a3, SVector *a4,
                                 int a5, int a6, int a7, short a8, short a9, int a10);
extern int  __fastcall fn_44dca0(int a, int b, int arg0, short arg1);
extern void __fastcall fn_4585e0(void *p);
extern void __fastcall fn_458630(void *p);
extern void __fastcall fn_45ef80(Vec3i *p, SVector *out, float f);
extern void __fastcall fn_45f270(SVector *p);

s16 __fastcall t_426170(Spark *self)
{
    Parent  *parent;
    Spark2  *sub;
    u16      h;
    u8       a14;
    u8       a18;
    SVector *v1;
    SVector *v2;
    SVector  v24;
    SVector  v2c;
    Corner   poly[4];
    s16      w;

    parent = self->parent;

    if (self->f40 == 3) {
        self->f40 = 0;
        if (++self->f38 == 8) {
            if (g_004c6558 == 5 || self->f3c == 4) {
                if ((*g_004b5c58 & 0x600) == 0) {
                    s16 *pw = &parent->words[self->f06];
                    *pw &= 0x7fff;
                    self->f00 = 0;
                    return (int)pw;
                }
                self->f3c = 0;
            }
            self->f3c++;
            self->f38 = 0;
        }
        if (self->f3c >= 3) {
            if (++self->f3e > 15)
                self->f3e = 15;
        } else if (self->f3a == 0) {
            if (self->f3e == 6)
                self->f3a = 1;
            else
                self->f3e++;
        } else {
            if (--self->f3e < 6)
                self->f3a ^= 1;
        }
    }

    a18 = (u8)(((self->f38 & 3) + 4) << 4);
    a14 = (u8)(((self->f38 & 4) + 0x18) << 3);
    self->f40++;
    self->f36 = g_00a31b70[self->f3e];

    if (parent->f20 != 0 && (parent->flags & 0x40000) != 0) {
        w   = parent->words[self->f06];
        sub = parent->slots[self->f06];
        if (w & 0x2000) {
            w &= 0x7fff;
            parent->words[self->f06] = w;
            self->f00 = 0;
            return w;
        }

        h = sub->info->h;
        if (h <= 0x14)
            h = 0x14;
        if (h >= 0x28)
            h = 0x28;

        v1 = &self->sv14;
        fn_40c460((Ent *)sub, v1);
        self->f1e = -g_00a5c66a;
        self->f20 = 0;

        if (sub->ent != 0) {
            v2 = &self->sv2c;
            fn_40c460(sub->ent, v2);
            fn_4585e0(g_00a5c680);
            fn_458630(g_00a5c680);

            ((int *)&g_00546b00.v0)[0] = ((int *)v1)[0];
            ((int *)&g_00546b00.v0)[1] = ((int *)v1)[1];
            {
                int *work = (int *)&g_005d9418;
                work[0] = (g_00546b00.rmat.m00 * g_00546b00.v0.vx + g_00546b00.rmat.m01 * g_00546b00.v0.vy + g_00546b00.rmat.m02 * g_00546b00.v0.vz) >> 12;
                work[1] = (g_00546b00.rmat.m11 * g_00546b00.v0.vy + g_00546b00.rmat.m10 * g_00546b00.v0.vx + g_00546b00.rmat.m12 * g_00546b00.v0.vz) >> 12;
                work[2] = (g_00546b00.rmat.m21 * g_00546b00.v0.vy + g_00546b00.rmat.m20 * g_00546b00.v0.vx + g_00546b00.rmat.m22 * g_00546b00.v0.vz) >> 12;
                work[0] += g_00546b00.tr_x;
                work[1] += g_00546b00.tr_y;
                work[2] += g_00546b00.tr_z;
            }
            g_00546b00.sxy[3].vx = (s16)g_005d9418.z;
            fn_45ef80(&g_005d9418, &g_00546b00.sxy[0], 1.0f);
            g_00546b00.otz = g_005d9418.z / 4;
            v24.vx = g_00546b00.sxy[0].vx;
            v24.vy = g_00546b00.sxy[0].vy;
            fn_45f270(&v24);

            ((int *)&g_00546b00.v0)[0] = ((int *)v2)[0];
            ((int *)&g_00546b00.v0)[1] = ((int *)v2)[1];
            {
                int *work = (int *)&g_005d9418;
                work[0] = (g_00546b00.rmat.m00 * g_00546b00.v0.vx + g_00546b00.rmat.m01 * g_00546b00.v0.vy + g_00546b00.rmat.m02 * g_00546b00.v0.vz) >> 12;
                work[1] = (g_00546b00.rmat.m11 * g_00546b00.v0.vy + g_00546b00.rmat.m10 * g_00546b00.v0.vx + g_00546b00.rmat.m12 * g_00546b00.v0.vz) >> 12;
                work[2] = (g_00546b00.rmat.m21 * g_00546b00.v0.vy + g_00546b00.rmat.m20 * g_00546b00.v0.vx + g_00546b00.rmat.m22 * g_00546b00.v0.vz) >> 12;
                work[0] += g_00546b00.tr_x;
                work[1] += g_00546b00.tr_y;
                work[2] += g_00546b00.tr_z;
            }
            g_00546b00.sxy[3].vx = (s16)g_005d9418.z;
            fn_45ef80(&g_005d9418, &g_00546b00.sxy[0], 1.0f);
            g_00546b00.otz = g_005d9418.z / 4;
            v2c.vx = g_00546b00.sxy[0].vx;
            v2c.vy = g_00546b00.sxy[0].vy;
            fn_45f270(&v2c);

            self->f20 = (s16)-fn_41ae90(v24.vx - v2c.vx, v24.vy - v2c.vy);
        }

        fn_422d50(self);

        poly[1].x = -h;
        poly[3].x = -h;
        poly[2].y = (s16)(-5 * h / 2);
        poly[3].y = (s16)(-5 * h / 2);
        poly[0].y = (s16)(h >> 2);
        poly[1].y = (s16)(h >> 2);
        poly[0].z = 0;
        poly[1].z = 0;
        poly[2].z = 0;
        poly[3].z = 0;
        poly[0].x = (s16)h;
        poly[2].x = (s16)h;

        fn_425880((SVector *)&poly[3], (SVector *)&poly[2],
                  (SVector *)&poly[1], (SVector *)&poly[0],
                  self->f44,
                  (((int)self->f36 << 8) | a14) << 8 | a18,
                  ((((int)self->f34 | 0x20) << 8) | a14) << 8 | (a18 + 0xf),
                  (s16)(((a14 + 0x1f) << 8) | a18),
                  (s16)(((a14 + 0x1f) << 8) | (a18 + 0xf)),
                  g_00a2d7ec);

        if (fn_418dd0() & 1)
            return fn_44dca0((int)parent, 0, 0, (s16)h);
    }
}
