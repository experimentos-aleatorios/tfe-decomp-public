/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459280..0x00459360 (TU 26, 222 B code / 224 B span).
 * - Semantics: GTE-style 3x3 fixed-point (Q12) matrix-vector rotation + translation
 *   into g_00546b84..c and caller output vector.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>

typedef struct SVector { short vx; short vy; short vz; short pad; } SVector;
typedef struct Mat3x3s { short m00, m01, m02; short m10, m11, m12; short m20, m21, m22; } Mat3x3s;

extern SVector g_00546b60;
extern int g_00546b84;
extern int g_00546b88;
extern int g_00546b8c;
extern Mat3x3s g_00546bd8;
extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;
extern int g_00546c48;

int __fastcall t_459280(SVector *in, int *out, int *out2)
{
    int vx, vy, vz;
    int x, y, z;
    int r;

    g_00546b60 = *in;
    vx = g_00546b60.vx;
    vy = g_00546b60.vy;
    vz = g_00546b60.vz;

    x = g_00546bd8.m00 * vx + g_00546bd8.m01 * vy;
    x += g_00546bd8.m02 * vz;
    x >>= 12;
    x += g_00546c38;
    g_00546b84 = x;

    y = g_00546bd8.m10 * vx + g_00546bd8.m11 * vy;
    y += g_00546bd8.m12 * vz;
    y >>= 12;
    y += g_00546c3c;
    g_00546b88 = y;

    z = g_00546bd8.m20 * vx + g_00546bd8.m21 * vy;
    z += g_00546bd8.m22 * vz;
    z >>= 12;
    z += g_00546c40;
    g_00546b8c = z;

    out[0] = x;
    out[1] = g_00546b88;
    out[2] = g_00546b8c;
    r = g_00546c48;
    out2[0] = r;
    return r;
}
