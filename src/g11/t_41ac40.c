/*
 * probes/r_41ac40/READABLE.c -- Clean C reconstruction of PC.EXE @ 0x0041ac40
 *
 * PORT NOTES:
 * - Target: 78 B of code plus 2 B alignment (80 B span) in GAME / TU 11.
 * - Semantics: fills a pair of duplicated 16-bit fields in the destination
 *   object from two module globals, from a source object field, and from the
 *   constant 0x2d; it also stores the source object pointer in the destination.
 * - Inputs: __fastcall(src = ECX, dst = EDX). The source field is at +0x2b6.
 * - Globals: extern shorts g_00a2da5c and g_00a2da5e.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 * - Verification: 80/80 B, differing=0, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Src {
    unsigned char pad[0x2b6];
    short f_2b6;
} Src;

typedef struct Dst {
    short f_00;
    short f_02;
    short f_04;
    short f_06;
    short f_08;
    short f_0a;
    short f_0c;
    short f_0e;
    short f_10;
    short f_12;
    short f_14;
    short f_16;
    short f_18;
    short f_1a;
    short f_1c;
    unsigned char pad_1e_120[0x120 - 0x1e];
    short f_120;
    unsigned char pad_122_148[0x148 - 0x122];
    void *f_148;
} Dst;

extern short g_00a2da5c;
extern short g_00a2da5e;

void __fastcall t_41ac40(Src *src, Dst *dst)
{
    short v;

    dst->f_18 = g_00a2da5c;
    dst->f_00 = g_00a2da5c;
    v = -g_00a2da5e;
    dst->f_1c = v;
    dst->f_04 = v;
    {
        short ax = (short)(src->f_2b6 + dst->f_120);
        dst->f_148 = src;
        dst->f_1a = ax;
        dst->f_02 = ax;
    }
    dst->f_10 = 0x2d;
    dst->f_08 = 0x2d;
}
