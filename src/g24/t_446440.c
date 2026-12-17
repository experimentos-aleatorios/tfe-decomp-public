/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00446440 (230 B code / 240 B span), TU 24 (GAME).
 * - Transforms 3D short vector v by 3x3 fixed-point matrix g_00546bd8 (>> 12),
 *   adds translation (g_00546c38..g_00546c40), writes *out = (short)z, and projects via fn_45ef80.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 /nologo /Gr /O2 /c under wibo 1.2.0.
 */
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>

typedef struct Mat3x3s { short m00,m01,m02,m10,m11,m12,m20,m21,m22; } Mat3x3s;

extern Mat3x3s g_00546bd8;
extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;
extern int g_005d9418;
extern int g_005d941c;
extern int g_005d9420;
extern void __fastcall fn_45ef80(int *p, int d, float f);

void __fastcall t_446440(short *v, int d, short *out)
{
    int x, y, z;
    x = g_00546bd8.m02 * v[2] + g_00546bd8.m01 * v[1];
    x += g_00546bd8.m00 * v[0];
    x >>= 12;
    g_005d9418 = x;
    y = g_00546bd8.m12 * v[2] + g_00546bd8.m11 * v[1];
    y += g_00546bd8.m10 * v[0];
    y >>= 12;
    g_005d941c = y;
    z = g_00546bd8.m22 * v[2] + g_00546bd8.m21 * v[1];
    z += g_00546bd8.m20 * v[0];
    z >>= 12;
    g_005d9418 += g_00546c38;
    g_005d941c += g_00546c3c;
    z += g_00546c40;
    g_005d9420 = z;
    *out = (short)z;
    fn_45ef80(&g_005d9418, d, 4.0f);
}
