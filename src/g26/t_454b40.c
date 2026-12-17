/*
 * probes/r_454b40/READABLE.c -- Clean C reconstruction of 0x00454b40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454b40..0x00454b80 (59 B code / 64 B span, TU 26).
 * - Semantics: Initializes a 0x12-byte struct: stores the register args at +0
 *   and copies two int args (truncated to 16 bits) into +2/+4/+6 and duplicates
 *   them at +c/+e; clears +8,+a,+10,+11. Returns self.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct R454b40 {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
    unsigned short f8;
    unsigned short fa;
    unsigned short fc;
    unsigned short fe;
    unsigned char  f10;
    unsigned char  f11;
} R454b40;

R454b40 *__fastcall t_454b40(R454b40 *self, unsigned short a1, unsigned short a2,
                              unsigned int a3, unsigned int a4)
{
    self->f0 = a1;
    self->f2 = (unsigned short)a2;
    self->f4 = (unsigned short)a3;
    self->f6 = (unsigned short)a4;
    self->f8 = 0;
    self->fa = 0;
    self->fc = (unsigned short)a3;
    self->fe = (unsigned short)a4;
    self->f10 = 0;
    self->f11 = 0;
    return self;
}
