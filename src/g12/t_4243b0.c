/*
 * src/g12/t_4243b0.c -- Clean C reconstruction of 0x004243b0 (28 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004243b0..0x004243d0 (TU 12, GAME).
 * - Semantics: Initializes dst->type = 0x1c, copies two 32-bit fields from src into
 *   dst->f14/f18, and stores (short)b into dst->f04.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Src_4243b0 {
    int f00;
    int f04;
} Src_4243b0;

typedef struct Dst_4243b0 {
    short type;
    short pad02;
    short f04;
    unsigned char pad06[0x0e];
    int f14;
    int f18;
} Dst_4243b0;

void __fastcall t_4243b0(Src_4243b0 *src, Dst_4243b0 *dst, int a, int b)
{
    (void)a;
    dst->type = 0x1c;
    dst->f14 = src->f00;
    dst->f18 = src->f04;
    dst->f04 = (short)b;
}
