/*
 * probes/r_440a90/READABLE.c -- Clean C reconstruction of 0x00440a90
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00440a90..0x00440ac7 (TU 23, 55 B code / 64 B span).
 * - Semantics: For two optional primitive arrays in `this`, initialize the GPU
 *   code byte of each entry. Array at +0x2188: 960 entries, stride 0x34, code
 *   0x3C at +7. Array at +0x2184: 768 entries, stride 0x28, code 0x34 at +7.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Prim34 {
    unsigned char pad0[7];
    unsigned char code;
    unsigned char pad8[0x2c];
} Prim34; /* sizeof == 0x34 */

typedef struct Prim28 {
    unsigned char pad0[7];
    unsigned char code;
    unsigned char pad8[0x20];
} Prim28; /* sizeof == 0x28 */

typedef struct Ctx440a90 {
    unsigned char pad0[0x2184];
    Prim28 *p28; /* +0x2184 */
    Prim34 *p34; /* +0x2188 */
} Ctx440a90;

void __fastcall t_440a90(Ctx440a90 *self)
{
    Prim34 *p34;
    Prim28 *p28;
    int i;

    p34 = self->p34;
    p28 = self->p28;

    if (p34 != 0) {
        unsigned char *p = (unsigned char *)p34 + 7;
        for (i = 0x3c0; i != 0; i--) {
            *p = 0x3c;
            p += 0x34;
        }
    }

    if (p28 != 0) {
        unsigned char *p = (unsigned char *)p28 + 7;
        for (i = 0x300; i != 0; i--) {
            *p = 0x34;
            p += 0x28;
        }
    }
}
