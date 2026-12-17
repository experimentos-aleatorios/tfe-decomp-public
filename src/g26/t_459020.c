/*
 * src/g26/t_459020.c -- Clean C reconstruction of 0x00459020
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459020..0x00459280 (594 B code, 608 B span, TU 26, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Projects vectors through g_00546bd8, normalizes/expands via fn_425b80/fn_45ef80,
 *   computes a cross-like helper via fn_425bb0, writes four screen-space short pairs,
 *   ORs g_00546c48 into the output flag, and returns the saved g_00546b00.otz scalar.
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

typedef struct S {
    unsigned short f0;
    unsigned char  pad2[4];
    unsigned short f6;
    unsigned int   f8;
    unsigned int   fc;
    unsigned char  pad10[12];
    unsigned short f1c;
    unsigned short f1e;
    unsigned short f20;
    unsigned char  pad22[18];
    unsigned short f34;
    unsigned char  pad36[2];
    unsigned short f38;
    unsigned short f3a;
    unsigned short f3c;
    unsigned short f3e;
    unsigned int   f40;
} S;

typedef struct GteDataRegs {
    unsigned char pad00[0x60];
    SVector v0;
    SVector v1;
    SVector v2;
    unsigned char pad78[0x1e];
    SVector sxy[4];
    unsigned char padb6[2];
    int otz;
} GteDataRegs;

extern GteDataRegs g_00546b00;
extern Mat3x3s g_00546bd8;
extern int g_00546c48;
extern S g_005d9418;

extern void __fastcall fn_40bd90(Mat3x3s *m, Vec3s *v, int *out);
extern void __fastcall fn_425b80(S *p);
extern void __fastcall fn_425bb0(SVector *a, SVector *b, short *out);
extern void __fastcall fn_45ef80(S *p, SVector *v, float s);

int __fastcall t_459020(SVector *a, SVector *b, SVector *c, SVector *d,
                        SVector *out1, SVector *out2, SVector *out3,
                        SVector *out4, int unused, int *outFlag)
{
    int saved;

    g_00546b00.v0 = *a;
    g_00546b00.v1 = *b;
    g_00546b00.v2 = *c;

    fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b00.v0, (int *)&g_005d9418);
    fn_425b80(&g_005d9418);
    g_00546b00.sxy[3].vx = (short)g_005d9418.f8;
    fn_45ef80(&g_005d9418, &g_00546b00.sxy[0], 1.0f);

    fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b00.v2, (int *)&g_005d9418);
    fn_425b80(&g_005d9418);
    g_00546b00.sxy[3].vz = (short)g_005d9418.f8;
    fn_45ef80(&g_005d9418, &g_00546b00.sxy[2], 1.0f);

    fn_425bb0(&g_00546b00.v1, &g_00546b00.sxy[1], &g_00546b00.sxy[3].vy);

    g_00546b00.otz = (int)g_005d9418.f8 / 4;

    out1->vx = g_00546b00.sxy[0].vx;
    out1->vy = g_00546b00.sxy[0].vy;
    out2->vx = g_00546b00.sxy[1].vx;
    out2->vy = g_00546b00.sxy[1].vy;
    out3->vx = g_00546b00.sxy[2].vx;
    out3->vy = g_00546b00.sxy[2].vy;

    *outFlag = g_00546c48;
    saved = g_00546b00.otz;
    g_00546b00.v0 = *d;

    {
        int *work = (int *)&g_005d9418;

        work[0] = ((int)g_00546bd8.m00 * (int)g_00546b00.v0.vx +
                   (int)g_00546bd8.m01 * (int)g_00546b00.v0.vy +
                   (int)g_00546bd8.m02 * (int)g_00546b00.v0.vz) >> 12;
        work[1] = ((int)g_00546bd8.m11 * (int)g_00546b00.v0.vy +
                   (int)g_00546bd8.m10 * (int)g_00546b00.v0.vx +
                   (int)g_00546bd8.m12 * (int)g_00546b00.v0.vz) >> 12;
        work[2] = ((int)g_00546bd8.m21 * (int)g_00546b00.v0.vy +
                   (int)g_00546bd8.m20 * (int)g_00546b00.v0.vx +
                   (int)g_00546bd8.m22 * (int)g_00546b00.v0.vz) >> 12;
    }

    fn_425b80(&g_005d9418);
    g_00546b00.sxy[3].vx = (short)g_005d9418.f8;
    fn_45ef80(&g_005d9418, &g_00546b00.sxy[0], 1.0f);

    g_00546b00.otz = (int)g_005d9418.f8 / 4;

    out4->vx = g_00546b00.sxy[0].vx;
    out4->vy = g_00546b00.sxy[0].vy;
    {
        int flags = g_00546c48;
        *outFlag = flags | *outFlag;
    }

    return saved;
}
