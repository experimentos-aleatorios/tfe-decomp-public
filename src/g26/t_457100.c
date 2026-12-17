/*
 * probes/r_457100/READABLE.c -- Clean C reconstruction of 0x00457100 (19 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457100 (TU 26, GAME).
 * - Semantics: Initializes a PS1-style POLY_FT4 primitive header: sets code byte
 *   to 0x2c and sets the tag word's top byte to 0x09 while preserving lower 24 bits.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct PolyFT4 {
    unsigned char pad0[4];
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    unsigned char pad8[32];
} PolyFT4; /* sizeof == 0x28 */

void __fastcall t_457100(PolyFT4 *p)
{
    unsigned int tag;

    tag = *(unsigned int *)p;
    p->code = 0x2c;
    tag = (tag & 0x00ffffff) | 0x09000000;
    *(unsigned int *)p = tag;
}
