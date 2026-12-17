/*
 * probes/r_459360/READABLE.c -- Clean C reconstruction of 0x00459360 (683 B code / 688 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459360..0x00459610 (TU 26, GAME, 683 B code / 688 B span).
 * - Semantics: PS1-style GTE RotTransPers3 + POLY_GT3 setup & AddPrim. Transforms
 *   three 16-bit vertex positions (v0, v1, v2) through the current GTE matrix/translation
 *   (g_00546bd8 / g_00546c38..40), projects them into g_00546b96[0..2] with Z stored in
 *   g_00546b96[3], sets g_00546bb8 = z2 / 4, fills a POLY_GT3 primitive (colors, screen
 *   xy0..2, UVs, tpage), inserts it via fn_454d20(ot, poly), and returns 0.
 * - Signature: int __fastcall t_459360(SVector *v0, SVector *v1, SVector *v2, ..., int unused)
 *   (ecx=v0, edx=v1, 10 stack args, ret 0x28).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 688/688 B span, 0 differing bytes, 71 relocs, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

typedef struct Vec3s {
    short x;
    short pad0;
    short y;
    short pad1;
    short z;
    short pad2;
} Vec3s;

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct SVector2 {
    short vx;
    short vy;
} SVector2;

typedef struct Vec3i {
    int x;
    int y;
    int z;
} Vec3i;

typedef struct PolyGT3 {
    unsigned int tag;
    unsigned char r0, g0, b0, code;
    SVector2 xy0;
    unsigned int uv0;
    unsigned char r1, g1, b1, pad13;
    SVector2 xy1;
    unsigned int uv1;
    unsigned char r2, g2, b2, pad1f;
    SVector2 xy2;
    unsigned short uv2;
} PolyGT3;

extern Mat3x3s g_00546bd8;
extern SVector g_00546b60;
extern SVector g_00546b68;
extern SVector g_00546b70;
extern SVector g_00546b96[4];
extern int g_00546bb8;
extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;
extern Vec3i g_005d9418;

extern void __fastcall fn_40bd90(Mat3x3s *m, Vec3s *v, int *out);
extern void __fastcall fn_425b80(Vec3i *p);
extern void __fastcall fn_454d20(void *ot, PolyGT3 *p);
extern void __fastcall fn_45ef80(Vec3i *p, SVector *out, float s);

int __fastcall t_459360(
    SVector *v0, SVector *v1, SVector *v2,
    unsigned int *uv0, unsigned int *uv1, unsigned short *uv2,
    unsigned char *c0, unsigned char *c1, unsigned char *c2,
    PolyGT3 *poly, void *ot, int unused)
{
    SVector2 xy0;
    SVector2 xy1;
    SVector2 xy2;

    g_00546b60 = *v0;
    g_00546b68 = *v1;
    g_00546b70 = *v2;

    fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b60, &g_005d9418.x);
    g_005d9418.x += g_00546c38;
    g_005d9418.y += g_00546c3c;
    g_005d9418.z += g_00546c40;
    g_00546b96[3].vx = (short)g_005d9418.z;
    fn_45ef80(&g_005d9418, &g_00546b96[0], 1.0f);

    fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b70, &g_005d9418.x);
    g_005d9418.x += g_00546c38;
    g_005d9418.y += g_00546c3c;
    g_005d9418.z += g_00546c40;
    g_00546b96[3].vz = (short)g_005d9418.z;
    fn_45ef80(&g_005d9418, &g_00546b96[2], 1.0f);

    g_005d9418.x = (g_00546bd8.m00 * g_00546b68.vx + g_00546bd8.m01 * g_00546b68.vy + g_00546bd8.m02 * g_00546b68.vz) >> 12;
    g_005d9418.y = (g_00546bd8.m10 * g_00546b68.vx + g_00546bd8.m11 * g_00546b68.vy + g_00546bd8.m12 * g_00546b68.vz) >> 12;
    g_005d9418.z = (g_00546bd8.m20 * g_00546b68.vx + g_00546bd8.m21 * g_00546b68.vy + g_00546bd8.m22 * g_00546b68.vz) >> 12;
    fn_425b80(&g_005d9418);
    g_00546b96[3].vy = (short)g_005d9418.z;
    fn_45ef80(&g_005d9418, &g_00546b96[1], 1.0f);

    g_00546bb8 = g_005d9418.z / 4;

    xy0.vx = g_00546b96[0].vx;
    xy0.vy = g_00546b96[0].vy;
    xy1.vx = g_00546b96[1].vx;
    xy1.vy = g_00546b96[1].vy;
    xy2.vx = g_00546b96[2].vx;
    xy2.vy = g_00546b96[2].vy;

    poly->r0 = c0[0];
    poly->g0 = c0[1];
    poly->b0 = c0[2];
    poly->xy0 = xy0;
    poly->xy1 = xy1;
    poly->xy2 = xy2;
    poly->uv0 = *uv0;
    poly->r1 = c1[0];
    poly->g1 = c1[1];
    poly->b1 = c1[2];
    poly->uv1 = *uv1;
    poly->r2 = c2[0];
    poly->g2 = c2[1];
    poly->b2 = c2[2];
    poly->uv2 = *uv2;

    fn_454d20(ot, poly);
    return 0;
}
