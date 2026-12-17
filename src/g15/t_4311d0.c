/*
 * probes/r_4311d0/READABLE.c -- Clean C reconstruction of 0x004311d0..0x00431230 (95 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004311d0..0x00431230 (95 B code / 96 B span, merged census rows
 *   0x004311d0 [16 B] + 0x004311e0 [80 B], TU 15, GAME).
 * - Semantics: Sets actor->f0c = v0c, sets flags_248 |= 0x100, stores v2d2/v2d4 into
 *   actor->f2d2/f2d4, and when f2f2 is neither 2 nor 3 and f30a != 0, sets bit 1 of
 *   actor->arr_ee[actor->sub_20->inner_04->idx_46] and returns a pointer to that entry.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B merged span (95 B code), 0 differing bytes, 0 relocs,
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct SubInner4311d0 {
    unsigned char pad_00[0x46];
    unsigned char idx_46;
} SubInner4311d0;

typedef struct Sub4311d0 {
    unsigned int pad_00;
    SubInner4311d0 *inner_04;
} Sub4311d0;

typedef struct Actor4311d0 {
    unsigned char pad_00[0x0c];
    int f0c;
    unsigned char pad_10[0x10];
    Sub4311d0 *sub_20;
    unsigned char pad_24[0xca];
    unsigned short arr_ee[16];
    unsigned char pad_10e[0x13a];
    unsigned int flags_248;
    unsigned char pad_24c[0x86];
    short f2d2;
    short f2d4;
    unsigned char pad_2d6[0x1c];
    unsigned char f2f2;
    unsigned char pad_2f3[0x17];
    unsigned char f30a;
} Actor4311d0;

unsigned short * __fastcall t_4311d0(Actor4311d0 *a, int v0c, short v2d2, short v2d4)
{
    a->f0c = v0c;
    a->flags_248 |= 0x100;
    a->f2d2 = v2d2;
    a->f2d4 = v2d4;
    if (a->f2f2 != 2 && a->f2f2 != 3 && a->f30a != 0) {
        unsigned short *p = &a->arr_ee[a->sub_20->inner_04->idx_46];
        *p |= 2;
        return p;
    }
}
