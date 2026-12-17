/*
 * probes/r_458a20/READABLE.c -- Clean C reconstruction of 0x00458a20 (20 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458a20..0x00458a34 (TU 26, leaf).
 * - Semantics: copies 3 consecutive dwords from *src (edx) into dst (ecx)
 *   at offsets +0x14, +0x18, +0x1c, returning dst. __fastcall: ecx=dst, edx=src.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Dst458a20 {
    unsigned char pad0[0x14];
    unsigned int f14;
    unsigned int f18;
    unsigned int f1c;
} Dst458a20;

typedef struct Src458a20 {
    unsigned int v0;
    unsigned int v4;
    unsigned int v8;
} Src458a20;

Dst458a20 *__fastcall t_458a20(Dst458a20 *dst, const Src458a20 *src)
{
    dst->f14 = src->v0;
    dst->f18 = src->v4;
    dst->f1c = src->v8;
    return dst;
}
