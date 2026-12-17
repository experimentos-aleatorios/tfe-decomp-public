/*
 * probes/r_44f740/READABLE.c -- Clean C reconstruction of 0x0044f740 (112 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044f740..0x0044f7b0 (TU 26, 112 B).
 * - Semantics: Stores two 3-component short vectors into four global vec3 slots
 *   (slots at 0xa5c668 and 0xa5c670 get v1; slots at 0xa5c660 and 0xa5c678
 *   get v2) and clears the word flag at 0xa5c7b4.
 * - Calling convention: __fastcall, 6 short args (ecx=v1.x, edx=v1.y,
 *   stack: v1.z, v2.x, v2.y, v2.z), callee cleans 0x10 bytes.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Vec3s {
    short x;
    short y;
    short z;
} Vec3s;

extern Vec3s g_00a5c660;
extern Vec3s g_00a5c668;
extern Vec3s g_00a5c670;
extern Vec3s g_00a5c678;
extern short g_00a5c7b4;

void __fastcall t_44f740(short v1x, short v1y, short v1z, short v2x, short v2y, short v2z)
{
    g_00a5c668.x = v1x;
    g_00a5c668.y = v1y;
    g_00a5c668.z = v1z;

    g_00a5c670.x = v1x;
    g_00a5c670.y = v1y;
    g_00a5c670.z = v1z;

    g_00a5c660.x = v2x;
    g_00a5c660.y = v2y;
    g_00a5c660.z = v2z;

    g_00a5c678.x = v2x;
    g_00a5c678.y = v2y;
    g_00a5c678.z = v2z;

    g_00a5c7b4 = 0;
}
