/*
 * probes/r_4239c0/READABLE.c -- Clean C reconstruction of 0x004239c0 (42 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004239c0..0x004239f0 (TU 12, GAME).
 * - Semantics: If g_00a30b5c[idx] is nonzero, writes it into dst->f8 and initializes
 *   dst header fields (f0=0x10, f40=4, fc=0, f3c=0). Otherwise leaves dst untouched.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct S {
    unsigned short f0;
    unsigned char _pad0[6];
    int f8;
    int fc;
    unsigned char _pad1[0x2c];
    unsigned short f3c;
    int f40;
} S; /* sizeof >= 0x44 */

extern int g_00a30b5c[];

void __fastcall t_4239c0(int unused, S *dst, int unused2, int idx)
{
    int v = g_00a30b5c[idx];
    if (v != 0) {
        dst->f8 = v;
        dst->fc = 0;
        dst->f0 = 0x10;
        dst->f40 = 4;
        dst->f3c = 0;
    }
}
