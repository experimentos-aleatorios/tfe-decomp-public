/*
 * probes/r_424030/READABLE.c -- Clean C reconstruction of 0x00424030 (39 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00424030 (TU 12, GAME).
 * - Semantics: __fastcall leaf that initializes a destination record from a source:
 *   sets dst->f0 = 10, copies global g_00a31a04 into dst->f10, and copies three
 *   shorts (src->f0/f2/f4) into dst->f14/16/18. Signature carries two unused
 *   trailing __fastcall parameters (passed in registers/stack per MSVC convention).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a31a04;

typedef struct Src424030 {
    short f0;
    short f2;
    short f4;
} Src424030;

typedef struct Dst424030 {
    short f0;
    unsigned char _pad[14];
    int f10;
    short f14;
    short f16;
    short f18;
} Dst424030;

void __fastcall t_424030(Src424030 *src, Dst424030 *dst, int unused1, int unused2)
{
    int v = g_00a31a04;
    dst->f0 = 10;
    dst->f10 = v;
    dst->f14 = src->f0;
    dst->f16 = src->f2;
    dst->f18 = src->f4;
}
