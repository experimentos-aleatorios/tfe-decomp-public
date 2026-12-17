/*
 * src/g00/t_42e4c0.c -- Clean C reconstruction of 0x0042e4c0 (58 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e4c0..0x0042e500 (TU 14).
 * - Semantics: Given a struct whose +0x04 holds a pointer to an inner record, reads
 *   bytes at +0x20/+0x21 of that inner record and a dword at +0x10, then sets a u16
 *   flags field at +0x08 of the outer struct: starts at 1, becomes 3 if the +0x20
 *   byte is 0x5f, ORs 0x04 if the +0x21 byte is 0x5f, ORs 0x08 if the inner dword
 *   equals 0x112b0000, ORs 0x10 if it equals 0x401f0000.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 58/58 B code, 64 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Inner {
    unsigned char pad0[0x10];
    unsigned int code;        /* +0x10 */
    unsigned char pad1[0x0c]; /* +0x14 .. +0x1f */
    unsigned char c0;         /* +0x20 */
    unsigned char c1;         /* +0x21 */
} Inner;

typedef struct Outer {
    unsigned char pad0[0x04];
    Inner *inner;             /* +0x04 */
    unsigned short flags;     /* +0x08 */
} Outer;

void __fastcall t_42e4c0(Outer *o)
{
    Inner *p = o->inner;

    o->flags = 1;
    if (p->c0 == 0x5f)
        o->flags = 3;
    if (p->c1 == 0x5f)
        o->flags |= 0x04;
    if (p->code == 0x112b0000u)
        o->flags |= 0x08;
    if (p->code == 0x401f0000u)
        o->flags |= 0x10;
}
