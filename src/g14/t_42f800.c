/*
 * src/g14/t_42f800.c -- Clean C reconstruction of 0x0042f800 (101 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042f800 (GAME / TU 14); exported as t_42f800.
 * - Inputs: Obj *a in ECX (fastcall), unsigned char *b in EDX; returns an int predicate.
 * - Semantics: returns 1 when: the object's signed short count at +0x2c2 is
 *   non-positive; b equals &a->marker (+0x1bc); fn_433c00(a) is nonzero; or the
 *   signed short flags at +0x108 have any bit in 0x1f00 set. Otherwise returns
 *   1 iff b[1] == 0x0d, else 0.
 * - The signed short flag field is intentional: the original compiler emits a
 *   word load followed by AND 0x1f00 and a word test (not a byte test).
 * - Helper fn_433c00 is an external fastcall function.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj {
    unsigned char pad0[0x108];
    signed short flags;
    unsigned char pad1[0x1bc - 0x10a];
    unsigned char marker;
    unsigned char pad2[0x2c2 - 0x1bd];
    short count;
} Obj;

extern int __fastcall fn_433c00(Obj *p);

int __fastcall t_42f800(Obj *a, unsigned char *b)
{
    if (a->count <= 0)
        return 1;
    if (b == &a->marker)
        return 1;
    if (fn_433c00(a) != 0)
        return 1;
    if ((a->flags & 0x1f00) != 0)
        return 1;
    return (b[1] == 0x0d) ? 1 : 0;
}
