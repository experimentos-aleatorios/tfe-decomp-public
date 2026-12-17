/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040c460..0x0040c5f5 (405 B code / 416 B span, TU 0, GAME).
 * - __fastcall(ecx=e, edx=out): copies camera basis/offset globals to GTE registers,
 *   projects e->(x,y,z)>>2 through g_546bd8 into g_00546b7c (CameraProj), writes out.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct CameraProj {
    short x, y, z, pad;
    int rx, ry, rz;
} CameraProj;
extern CameraProj g_00546b7c;
extern short g_00a5c662;
extern int   g_00546c38;
extern int   g_00546c3c;
extern int   g_00546c40;
extern int   g_00a5c660;
extern int   g_00a5c664;

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

extern int g_00546bd8;
extern int g_00546bdc;
extern int g_00546be0;
extern int g_00546be4;
extern short g_00546be8;
extern Mat3x3s g_546bd8;
extern SVector g_00546b60;

typedef struct CamSrc {
    Mat3x3s mat;
    short pad12;
    int w14;
    int w18;
    int w1c;
} CamSrc;

extern CamSrc g_00a5c6a0;

typedef struct Ent {
    unsigned char pad2c[0x2c];
    int x;
    int y;
    int z;
} Ent;

void __fastcall t_40c460(Ent *e, SVector *out)
{
    SVector v;
    int ra, rb, rc, t0, t1, t2;

    if (e == 0) {
        out->vz = 0;
        out->vy = 0;
        out->vx = 0;
        return;
    }

    ra = e->x;
    rb = e->y;
    rc = e->z;

    g_00546bd8 = *(int *)&g_00a5c6a0.mat.m00;
    g_00546bdc = *(int *)&g_00a5c6a0.mat.m02;
    g_00546be0 = *(int *)&g_00a5c6a0.mat.m11;
    g_00546be4 = *(int *)&g_00a5c6a0.mat.m20;
    g_00546be8 = g_00a5c6a0.mat.m22;
    g_00546c38 = g_00a5c6a0.w14;
    g_00546c3c = g_00a5c6a0.w18;

    v.vx = (short)(ra >> 2);
    v.vy = (short)(rb >> 2);
    v.vz = (short)(rc >> 2);

    g_00546c40 = g_00a5c6a0.w1c;

    g_00546b60 = v;

    t0 = g_546bd8.m00 * v.vx + g_546bd8.m01 * v.vy + g_546bd8.m02 * v.vz;
    g_00546b7c.rx = t0 >> 12;
    t1 = g_546bd8.m10 * v.vx + g_546bd8.m11 * v.vy + g_546bd8.m12 * v.vz;
    g_00546b7c.ry = t1 >> 12;
    t2 = g_546bd8.m20 * v.vx + g_546bd8.m21 * v.vy + g_546bd8.m22 * v.vz;
    g_00546b7c.rz = t2 >> 12;
    g_00546b7c.x = (short)g_00546b7c.rx;
    g_00546b7c.y = (short)g_00546b7c.ry;
    g_00546b7c.z = (short)g_00546b7c.rz;
    t0 >>= 12; t1 >>= 12; t2 >>= 12;

    out->vx = (short)((t0 >> 1) - g_00a5c660);
    out->vy = (short)((t1 >> 1) - g_00a5c662);
    out->vz = (short)((t2 >> 1) - g_00a5c664);
}
