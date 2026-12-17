/* PORT NOTES:
 * - Target: PC.EXE VA 0x0040c600..0x0040c77a (TU 0, GAME).
 * - __fastcall(ecx=obj, edx=dst): copies camera basis/offset globals,
 *   snapshots obj position into g_546b60, computes projected coords into
 *   g_546b7c/g_546b84..g_546b8c, writes 3 shorts to dst.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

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

typedef struct Object3D {
    unsigned char pad[0x2c];
    short x;
    unsigned char pad2e[2];
    short y;
    unsigned char pad32[2];
    short z;
} Object3D;

extern int g_00a5c6a0;
extern int g_00a5c6a4;
extern int g_00a5c6a8;
extern int g_00a5c6ac;
extern short g_00a5c6b0;
extern int g_00a5c6b4;
extern int g_00a5c6b8;
extern int g_00a5c6bc;

extern int g_00546bd8;
extern int g_00546bdc;
extern int g_00546be0;
extern int g_00546be4;
extern short g_00546be8;
extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;

extern SVector g_00546b60;
extern Mat3x3s g_546bd8;

typedef struct CameraProj {
    short x, y, z;
    short pad;
    int rx, ry, rz;
} CameraProj;

extern CameraProj g_00546b7c;

extern int g_00a5c660;
extern short g_00a5c662;
extern int g_00a5c664;

void __fastcall t_40c600(Object3D *o, short *dst)
{
    SVector v;
    short x, y, z;
    int iz;
    int iy;
    int ix;
    int r0, r1, r2, r2last;
    short t;

    x = o->x;
    y = o->y;
    z = o->z;

    g_00546bd8 = g_00a5c6a0;
    g_00546bdc = g_00a5c6a4;
    g_00546be0 = g_00a5c6a8;
    g_00546be4 = g_00a5c6ac;
    g_00546be8 = g_00a5c6b0;
    g_00546c38 = g_00a5c6b4;
    g_00546c3c = g_00a5c6b8;

    v.vx = x;
    v.vy = y;
    g_00546c40 = g_00a5c6bc;
    v.vz = z;
    g_00546b60 = v;

    ix = x;
    iy = y;
    iz = z;

    r0 = g_546bd8.m00 * ix + g_546bd8.m01 * iy + g_546bd8.m02 * iz;
    r1 = g_546bd8.m11 * iy + g_546bd8.m10 * ix + g_546bd8.m12 * iz;
    r2 = g_546bd8.m20 * ix + g_546bd8.m21 * iy;
    r2last = g_546bd8.m22 * iz;

    g_00546b7c.rx = r0 >> 12;
    g_00546b7c.ry = r1 >> 12;
    g_00546b7c.rz = (r2 + r2last) >> 12;
    g_00546b7c.x = (short)g_00546b7c.rx;
    g_00546b7c.y = (short)g_00546b7c.ry;
    g_00546b7c.z = (short)g_00546b7c.rz;
    r0 >>= 12;
    r1 >>= 12;
    r2 = (r2 + r2last) >> 12;
    dst[0] = (short)((r0 >> 1) - g_00a5c660);
    dst[1] = (short)((r1 >> 1) - g_00a5c662);
    dst[2] = (short)((r2 >> 1) - g_00a5c664);
}
