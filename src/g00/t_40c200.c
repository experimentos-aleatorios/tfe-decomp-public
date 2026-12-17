#include <stdio.h>
/* PORT NOTES: r_40c200 (PC.EXE 0x0040c200)
 *
 * Builds a 3x3 rotation/view basis from the camera block at 0x00a5c6a0,
 * transforms the p2-p1 delta vector through it in 12.12 fixed point
 * (>>12), and derives the projected screen coordinates written to `out`.
 *
 * Layout notes:
 *  - g_00546bd8 is the live Mat3x3s; g_00546b60 is the cached delta SVector.
 *  - g_00546b7c/b7e/b80 hold the 16-bit truncation of the transformed
 *    vector, g_00546b84/b88/b8c the full 32-bit results.
 *  - Screen mapping: x/z use (v+4)>>3, y uses 2*v+8.
 */
typedef struct SVector { short vx, vy, vz, pad; } SVector;
typedef struct Mat3x3s { short m00,m01,m02,m10,m11,m12,m20,m21,m22; } Mat3x3s;
typedef struct NodePos {
    unsigned char pad0[0x2c];
    short x;
    unsigned char pad1[2];
    short y;
    unsigned char pad2[2];
    short z;
} NodePos;

extern unsigned char g_00a5c6a0[];
extern Mat3x3s g_00546bd8;
extern SVector g_00546b60;
typedef struct TRes {
    short a, b, c, pad;
    int x, y, z;
} TRes;
extern TRes g_00546b7c;
extern int g_00546c38, g_00546c3c, g_00546c40;
extern short g_00a5c6b0;

void __fastcall t_40c200(NodePos *p1, NodePos *p2, int *out)
{
    SVector v;
    short bp;
    int sx, sy, sz;
    int *src = (int *)g_00a5c6a0;
    int *dst = (int *)&g_00546bd8;

    v.vx = p2->x - p1->x;
    v.vy = p2->y - p1->y;
    v.vz = p2->z - p1->z;

    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    g_00546c38 = src[5];
    g_00546c3c = src[6];
    g_00546c40 = src[7];

    g_00546b60 = v;

    g_00546b7c.x  = (int)g_00546bd8.m02 * v.vz;
    g_00546b7c.x += (int)g_00546bd8.m01 * v.vy;
    g_00546b7c.x += (int)g_00546bd8.m00 * v.vx;

    bp = g_00a5c6b0;
    g_00546b7c.y  = (int)g_00546bd8.m11 * v.vy;
    g_00546b7c.y += (int)g_00546bd8.m12 * v.vz;
    g_00546bd8.m22 = bp;
    g_00546b7c.y += (int)g_00546bd8.m10 * v.vx;

    g_00546b7c.z = (int)bp * v.vz + (int)g_00546bd8.m21 * v.vy + (int)g_00546bd8.m20 * v.vx;

    g_00546b7c.x = g_00546b7c.x >> 12;
    g_00546b7c.y = g_00546b7c.y >> 12;
    g_00546b7c.z = g_00546b7c.z >> 12;
    g_00546b7c.a = (short)g_00546b7c.x;
    g_00546b7c.b = (short)g_00546b7c.y;
    g_00546b7c.c = (short)g_00546b7c.z;
    sx = g_00546b7c.x;
    sy = g_00546b7c.y;
    sz = g_00546b7c.z;
    out[0] = (sx + 4) >> 3;
    out[1] = sy + sy + 8;
    out[2] = (sz + 4) >> 3;
}
