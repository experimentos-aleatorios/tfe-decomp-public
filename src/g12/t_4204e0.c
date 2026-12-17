/*
 * probes/r_4204e0/READABLE.c -- Clean C reconstruction of 0x004204e0 (37 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004204e0..0x00420510 (TU 12, leaf function).
 * - Semantics: Reads a byte field at offset 0x305 from the object pointed to by *(arg+0x18);
 *   returns 1 if that byte is 0x10, 0x11, or 0x12, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Inner {
    unsigned char pad[0x305];
    unsigned char val;
} Inner;

typedef struct Outer {
    unsigned char pad[0x18];
    Inner *inner;
} Outer;

int __fastcall t_4204e0(Outer *p)
{
    int v;
    v = p->inner->val;
    if (v == 0x10 || v == 0x11 || v == 0x12)
        return 1;
    return 0;
}
