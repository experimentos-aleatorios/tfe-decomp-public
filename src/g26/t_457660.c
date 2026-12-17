/*
 * probes/r_457660/READABLE.c -- Clean C reconstruction of 0x00457660
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457660..0x00457675 (21 B code / 32 B span, TU 26).
 * - Semantics: Set or clear the semi-transparency bit (bit 1, 0x02) in a
 *   PS1-style primitive's code byte at offset 7, based on the abe flag.
 *   This matches SetSemiTrans(p, abe) behavior used by callers.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct PolyFT4 {
    unsigned char pad0[4];
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    unsigned char pad8[32];
} PolyFT4; /* sizeof == 0x28 */

void __fastcall t_457660(PolyFT4 *p, int abe)
{
    if (abe) {
        p->code |= 0x02;
    } else {
        p->code &= 0xFD;
    }
}
