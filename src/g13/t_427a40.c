/* PORT NOTES (r_427a40 / TU 13):
 * - Spark/ribbon ring emitter.  __fastcall: ecx = OT table base, edx = angle A,
 *   stack args s1 (angle), s2 (colour), s3 (UV source).
 * - Per step two unit vectors are rotated through g_00546bd8, projected, four
 *   depth values averaged and one POLY_FT4 appended to the g_00a2d7cc ring
 *   while g_00a2d7e4 != 0x310.
 * - Compiler: MSVC 5.0 SP3 /Gr /O2.
 */
#include <stdlib.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

typedef struct SVector { s16 vx, vy, vz, pad; } SVector;
typedef struct Mat3x3s { s16 m00, m01, m02, m10, m11, m12, m20, m21, m22; } Mat3x3s;
typedef struct Vec3s { s16 x, pad0, y, pad1, z, pad2; } Vec3s;
typedef struct Vec3i { int x, y, z; } Vec3i;
typedef struct Src5 { int f0; int f4; s16 f8; s16 fa; } Src5;
typedef struct Pair { s16 x, y; } Pair;

typedef struct POLY_FT4 {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1e;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad26;
} POLY_FT4;

extern SVector g_00546b60;
extern SVector g_00546b96[4];
extern int g_00546bb8;
extern Mat3x3s g_00546bd8;
extern int g_00546c38, g_00546c3c, g_00546c40;
extern Vec3i g_005d9418;
extern POLY_FT4 *g_00a2d7cc;
extern int g_00a2d7e4;

extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern void __fastcall fn_40bd90(Mat3x3s *m, Vec3s *v, int *out);
extern void __fastcall fn_425b80(Vec3i *p);
extern void __fastcall fn_454d20(void *tableEntry, POLY_FT4 *out);
extern void __fastcall fn_45ef80(Vec3i *p, SVector *out, float f);

int __fastcall t_427a40(int ot, int A, int s1, int s2, Src5 *s3)
{
    int d7e4 = g_00a2d7e4;
    POLY_FT4 *out = g_00a2d7cc;
    SVector v2, v1, v3, v4;
    Pair v60, v14, v18, v1c;
    int d1, d2, d0;
    int sb, cb, sin0, cos0;
    int d3, avg, ang, k;

    v1.vx = (s16)(((short)fn_40cff0(A) * 100) >> 14);
    v3.vx = v1.vx;
    v2.vx = (s16)(((short)fn_40cff0(s1) * 100) >> 14);
    v4.vx = v2.vx;
    ang = 0;
    sin0 = fn_40d010(0);
    cos0 = fn_40cff0(0);
    sb = ((short)fn_40d010(s1) * 100) >> 14;
    cb = ((short)fn_40d010(A) * 100) >> 14;

    v1.vy = (s16)((sin0 * cb) >> 14);
    v1.vz = (s16)((cos0 * cb) >> 14);
    v2.vz = (s16)((cos0 * sb) >> 14);
    v2.vy = (s16)((sin0 * sb) >> 14);

    g_00546b60 = v1;
    fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b60, (int *)&g_005d9418);
    fn_425b80(&g_005d9418);
    g_00546b96[3].vx = (s16)g_005d9418.z;
    fn_45ef80(&g_005d9418, &g_00546b96[0], 1.0f);
    v60.x = g_00546b96[0].vx;
    v60.y = g_00546b96[0].vy;
    d1 = g_00546bb8 = (int)g_00546b96[3].vx / 4;

    g_00546b60 = v2;
    fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b60, (int *)&g_005d9418);
    g_005d9418.x += g_00546c38;
    g_005d9418.y += g_00546c3c;
    g_005d9418.z += g_00546c40;
    g_00546b96[3].vx = (s16)g_005d9418.z;
    fn_45ef80(&g_005d9418, &g_00546b96[0], 1.0f);
    v14.x = g_00546b96[0].vx;
    v14.y = g_00546b96[0].vy;
    d2 = g_00546bb8 = (int)g_00546b96[3].vx / 4;

    for (k = 32; k != 0; k--) {
        int s, c;

        ang += 0x800;
        s = fn_40d010(ang);
        c = fn_40cff0(ang);
        v3.vy = (s16)((s * cb) >> 14);
        v3.vz = (s16)((c * cb) >> 14);
        g_00546b60 = v3;
        fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b60, (int *)&g_005d9418);
        g_005d9418.x += g_00546c38;
        g_005d9418.y += g_00546c3c;
        g_005d9418.z += g_00546c40;
        g_00546b96[3].vx = (s16)g_005d9418.z;
        fn_45ef80(&g_005d9418, &g_00546b96[0], 1.0f);
        v18.x = g_00546b96[0].vx;
        v18.y = g_00546b96[0].vy;

        d0 = g_00546bb8 = (int)g_00546b96[3].vx / 4;
        v4.vy = (s16)((s * sb) >> 14);
        v4.vz = (s16)((c * sb) >> 14);
        g_00546b60 = v4;
        {
            int t2 = (int)g_00546bd8.m02 * v4.vz;
            int t1 = (int)g_00546bd8.m01 * v4.vy;
            g_005d9418.x = (t2 + t1 + (int)g_00546bd8.m00 * v2.vx) >> 12;
        }
        g_005d9418.y = ((int)g_00546bd8.m12 * v4.vz + (int)g_00546bd8.m11 * v4.vy +
                      (int)g_00546bd8.m10 * v2.vx) >> 12;
        g_005d9418.z = ((int)g_00546bd8.m22 * v4.vz + (int)g_00546bd8.m21 * v4.vy +
                      (int)g_00546bd8.m20 * v2.vx) >> 12;
        g_005d9418.x += g_00546c38;
        g_005d9418.y += g_00546c3c;
        g_005d9418.z += g_00546c40;
        g_00546b96[3].vx = (s16)g_005d9418.z;
        fn_45ef80(&g_005d9418, &g_00546b96[0], 1.0f);
        v1c.x = g_00546b96[0].vx;
        v1c.y = g_00546b96[0].vy;
        d3 = g_00546bb8 = (int)g_00546b96[3].vx / 4;

        avg = (d0 + d3 + d2 + d1) >> 2;
        if (avg < 0) avg = 0;
        if (avg > 0x7ff) avg = 0x7ff;

        if (d7e4 != 0x310) {
            *(int *)&out->x0 = *(int *)&v60;
            *(int *)&out->x1 = *(int *)&v14;
            *(int *)&out->x2 = *(int *)&v18;
            *(int *)&out->x3 = *(int *)&v1c;
            *(int *)&out->u0 = s3->f0;
            *(int *)&out->u1 = s3->f4;
            *(s16 *)&out->u2 = s3->f8;
            *(s16 *)&out->u3 = s3->fa;
            *(int *)&out->r0 = s2;
            out->code = 0x2e;
            fn_454d20((char *)ot + avg * 4, out);
            out++;
            d7e4++;
            v60 = v18;
            d1 = d0;
            v14 = v1c;
            d2 = d3;
        }
    }

    g_00a2d7cc = out;
    g_00a2d7e4 = d7e4;
    return d7e4;
}
