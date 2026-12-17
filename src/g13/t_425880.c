#include <math.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00425880 (t_425880), 760 bytes code / 768 bytes span.
 * - Signature: __fastcall, ret $0x20 (8 stack args).
 * - Builds a POLY_FT4 primitive from 4 projected points and emits it.
 * - Compiler: MSVC 5.0 SP3 /Gr /O2.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

typedef struct Vec3s {
    short x, pad0, y, pad1, z, pad2;
} Vec3s;

typedef struct Vec3i {
    int x;
    int y;
    int z;
} Vec3i;

typedef struct POLY_FT4 {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    short x0;
    short y0;
    u8 u0;
    u8 v0;
    u16 clut;
    short x1;
    short y1;
    u8 u1;
    u8 v1;
    u16 tpage;
    short x2;
    short y2;
    u8 u2;
    u8 v2;
    u16 pad1e;
    short x3;
    short y3;
    u8 u3;
    u8 v3;
    u16 pad26;
} POLY_FT4;

extern int g_00a2d7e4;
extern POLY_FT4 *g_00a2d7cc;
typedef struct GteRegs {
    unsigned char pad00[0x60];
    SVector v0;                /* +0x60 -> 0x00546b60 */
    SVector v1;                /* +0x68 -> 0x00546b68 */
    SVector v2;                /* +0x70 -> 0x00546b70 */
    unsigned char pad78[0x1e];
    SVector sxy[4];            /* +0x96 -> 0x00546b96 */
    unsigned char padb6[2];
    int otz;                   /* +0xb8 -> 0x00546bb8 */
    unsigned char padbc[0x1c];
    Mat3x3s rmat;              /* +0xd8 -> 0x00546bd8 */
} GteRegs;

extern GteRegs g_00546b00;
extern Vec3i g_005d9418;

extern void __fastcall fn_40bd90(Mat3x3s *m, Vec3s *v, int *out);
extern void __fastcall fn_425b80(Vec3i *p);
extern void __fastcall fn_425bb0(SVector *a, SVector *b, s16 *out);
extern void __fastcall fn_454d20(void *tableEntry, POLY_FT4 *out);
extern void __fastcall fn_45ef80(Vec3i *p, SVector *out, float f);

void __fastcall t_425880(SVector *a1, SVector *a2, SVector *a3, SVector *a4, int a5, int a6, int a7, short a8, short a9, int a10)
{
    if (g_00a2d7e4 == 0x310) {
        return;
    }

    ((int *)&g_00546b00.v0)[0] = ((int *)a1)[0];
    ((int *)&g_00546b00.v0)[1] = ((int *)a1)[1];
    ((int *)&g_00546b00.v1)[0] = ((int *)a2)[0];
    ((int *)&g_00546b00.v1)[1] = ((int *)a2)[1];
    ((int *)&g_00546b00.v2)[0] = ((int *)a3)[0];
    ((int *)&g_00546b00.v2)[1] = ((int *)a3)[1];

    fn_40bd90(&g_00546b00.rmat, (Vec3s *)&g_00546b00.v0, (int *)&g_005d9418);
    fn_425b80(&g_005d9418);
    g_00546b00.sxy[3].vx = (s16)g_005d9418.z;
    fn_45ef80(&g_005d9418, &g_00546b00.sxy[0], 1.0f);

    fn_40bd90(&g_00546b00.rmat, (Vec3s *)&g_00546b00.v2, (int *)&g_005d9418);
    fn_425b80(&g_005d9418);
    g_00546b00.sxy[3].vz = (s16)g_005d9418.z;
    fn_45ef80(&g_005d9418, &g_00546b00.sxy[2], 1.0f);

    fn_425bb0(&g_00546b00.v1, &g_00546b00.sxy[1], &g_00546b00.sxy[3].vy);

    g_00546b00.otz = g_005d9418.z / 4;

    *(u32 *)&g_00a2d7cc->r0 = (u32)a5;
    *(u32 *)&g_00a2d7cc->u0 = (u32)a6;
    *(u32 *)&g_00a2d7cc->u1 = (u32)a7;
    *(u16 *)&g_00a2d7cc->u2 = (u16)a8;
    *(u16 *)&g_00a2d7cc->u3 = (u16)a9;

    g_00a2d7cc->code = 0x2c;
    g_00a2d7cc->code |= 0x02;

    {
        short *q2 = &g_00a2d7cc->x2;
        short *q1 = &g_00a2d7cc->x1;
        short *q0 = &g_00a2d7cc->x0;
        q0[0] = g_00546b00.sxy[0].vx;
        q0[1] = g_00546b00.sxy[0].vy;
        q1[0] = g_00546b00.sxy[1].vx;
        q1[1] = g_00546b00.sxy[1].vy;
        q2[0] = g_00546b00.sxy[2].vx;
        q2[1] = g_00546b00.sxy[2].vy;
    }

    ((int *)&g_00546b00.v0)[0] = ((int *)a4)[0];
    ((int *)&g_00546b00.v0)[1] = ((int *)a4)[1];

    {
        s32 sx = (s32)g_00546b00.v0.vx;
        s32 sy = (s16)g_00546b00.v0.vy;
        s32 sz = (s16)g_00546b00.v0.vz;

        g_005d9418.x = ((s32)g_00546b00.rmat.m00 * sx + (s32)g_00546b00.rmat.m02 * sz + (s32)g_00546b00.rmat.m01 * sy) >> 12;
        g_005d9418.y = ((s32)g_00546b00.rmat.m10 * sx + (s32)g_00546b00.rmat.m12 * sz + (s32)g_00546b00.rmat.m11 * sy) >> 12;
        g_005d9418.z = ((s32)g_00546b00.rmat.m20 * sx + (s32)g_00546b00.rmat.m22 * sz + (s32)g_00546b00.rmat.m21 * sy) >> 12;
    }

    fn_425b80(&g_005d9418);
    g_00546b00.sxy[3].vx = (s16)g_005d9418.z;
    fn_45ef80(&g_005d9418, &g_00546b00.sxy[0], 1.0f);

    g_00546b00.otz = g_005d9418.z / 4;

    {
        short *q = &g_00a2d7cc->x3;
        q[0] = g_00546b00.sxy[0].vx;
        q[1] = g_00546b00.sxy[0].vy;
    }

    {
        int v;
        v = (int)g_00546b00.sxy[3].vy + (int)g_00546b00.sxy[3].vz * 2 + (int)g_00546b00.sxy[3].vx;
        if (v >= 0) {
            v >>= 4;
            if (v < 0) {
                v = 0;
            }
            if (v > 0x7ff) {
                v = 0x7ff;
            }
            fn_454d20((char *)a10 + v * 4, g_00a2d7cc);
            g_00a2d7cc = (POLY_FT4 *)((char *)g_00a2d7cc + 0x28);
            g_00a2d7e4++;
        }
    }
}
