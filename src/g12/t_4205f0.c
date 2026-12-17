/*
 * src/g00/t_4205f0.c -- Clean C reconstruction of 0x004205f0 (57 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004205f0..0x00420630 (TU 12, leaf function).
 * - Semantics: Reads a byte field at offset 0x309 of a structure pointed to by obj->inner
 *   (obj->inner at offset 0x18), returns 1 if the byte equals one of '0','C','D','K','E','M','L',
 *   otherwise 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B (57 code), 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Inner {
    unsigned char pad[0x309];
    unsigned char type;
} Inner;

typedef struct Outer {
    unsigned char pad[0x18];
    Inner *inner;
} Outer;

int __fastcall t_4205f0(Outer *obj)
{
    int c;
    c = obj->inner->type;
    if (c == 0x30 || c == 0x43 || c == 0x44 || c == 0x4b ||
        c == 0x45 || c == 0x4d || c == 0x4c)
        return 1;
    return 0;
}
