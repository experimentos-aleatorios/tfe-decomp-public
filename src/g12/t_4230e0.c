/*
 * probes/r_4230e0/READABLE.c -- Clean C reconstruction of 0x004230e0 (85 B + 11 B align = 96 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004230e0..0x0042313f (TU 12).
 * - Semantics: Initializes a destination struct from a source struct and a global; when global
 *   g_00a319b8 is nonzero, writes a type tag (5), copies src fields, sets scale fields (0x100),
 *   stores val into f44, clears f40, sets f38=0x80.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 85/85 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Src {
    short f0;
    short f2;
    short f4;
} Src;

typedef struct Dst {
    short f0;
    char pad2[14];
    int f10;
    short f14;
    short f16;
    short f18;
    char pad1a[0x2c - 0x1a];
    short f2c;
    short f2e;
    short f30;
    char pad32[0x38 - 0x32];
    short f38;
    char pad3a[0x40 - 0x3a];
    int f40;
    int f44;
} Dst;

extern int g_00a319b8;

void __fastcall t_4230e0(Src *src, Dst *dst, int val)
{
    dst->f10 = g_00a319b8;
    if (g_00a319b8 == 0) {
        return;
    }
    dst->f0 = 5;
    dst->f14 = src->f0;
    dst->f16 = src->f2;
    dst->f18 = src->f4;
    dst->f30 = 0x100;
    dst->f2e = 0x100;
    dst->f2c = 0x100;
    dst->f44 = val;
    dst->f40 = 0;
    dst->f38 = 0x80;
}
