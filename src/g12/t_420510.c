/*
 * src/g00/t_420510.c -- Clean C reconstruction of 0x00420510 (67 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00420510..0x00420560 (TU 12).
 * - Semantics: Tests a byte field at offset 0x30a of a struct pointed to by p+0x18; returns 1
 *   if the value is one of {0x2b,0x2c,0x2d,0x2e,0x33,0x39,0x3b,0x3a,0x3c}, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct S420510_Inner {
    unsigned char pad[0x30a];
    unsigned char val;
} S420510_Inner;

typedef struct S420510_Outer {
    unsigned char pad[0x18];
    S420510_Inner *inner;
} S420510_Outer;

int __fastcall t_420510(S420510_Outer *p) {
    int v = p->inner->val;
    if (v == 0x2b || v == 0x2c || v == 0x2d || v == 0x2e ||
        v == 0x33 || v == 0x39 || v == 0x3b || v == 0x3a || v == 0x3c)
        return 1;
    return 0;
}
