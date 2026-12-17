/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00425bb0..0x00425ca0 (TU 13, 228 B code / 240 B span, 19 relocs).
 * - Semantics: Rotates & translates short[3] vector by GTE 3x3 matrix g_00546bd8 + g_00546c38..40,
 *   writes *out = (short)z, and projects via fn_45ef80.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Mat3x3s { short m00,m01,m02,m10,m11,m12,m20,m21,m22; } Mat3x3s;
typedef struct Vec3i { int x,y,z; } Vec3i;
extern Mat3x3s g_00546bd8;
extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;
extern Vec3i g_005d9418;
extern void __fastcall fn_45ef80(Vec3i *v, int unused, float scale);
void __fastcall t_425bb0(short *v, int unused, short *out)
{
    int x, y, z;
    x = ((int)g_00546bd8.m02 * (int)v[2] + (int)g_00546bd8.m01 * (int)v[1] + (int)g_00546bd8.m00 * (int)v[0]) >> 12;
    g_005d9418.x = x;
    y = ((int)g_00546bd8.m12 * (int)v[2] + (int)g_00546bd8.m11 * (int)v[1] + (int)g_00546bd8.m10 * (int)v[0]) >> 12;
    g_005d9418.y = y;
    z = (int)g_00546bd8.m22 * (int)v[2] + (int)g_00546bd8.m21 * (int)v[1] + (int)g_00546bd8.m20 * (int)v[0];
    g_005d9418.z = z >> 12;
    g_005d9418.x += g_00546c38;
    g_005d9418.y += g_00546c3c;
    g_005d9418.z += g_00546c40;
    *out = (short)g_005d9418.z;
    fn_45ef80(&g_005d9418, unused, 1.0f);
}
