/*
 * src/g00/t_410f60.c -- Clean C reconstruction of 0x00410f60 (35 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00410f60..0x00410f90 (TU 0, GAME).
 * - Semantics: Looks up slot idx in outer->slots[]; if present and its flags byte has bit 1 set,
 *   adds inner->value into mid->accum and clears inner->value to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry_410f60 {
    unsigned char pad[8];
    unsigned char flags;
} Entry_410f60;

typedef struct Inner_410f60 {
    unsigned char pad[0x40];
    short value;
} Inner_410f60;

typedef struct Mid_410f60 {
    unsigned char pad0[4];
    Inner_410f60 *inner;
    unsigned char pad1[0x3C];
    short accum;
} Mid_410f60;

typedef struct Outer_410f60 {
    unsigned char pad[0x20];
    Mid_410f60 *mid;
    Entry_410f60 *slots[16];
} Outer_410f60;

void __fastcall t_410f60(Outer_410f60 *a, int idx)
{
    Entry_410f60 *p;
    Mid_410f60 *m;
    Inner_410f60 *in;
    short v;
    p = a->slots[idx];
    if (p == 0) return;
    if (!(p->flags & 2)) return;
    m = a->mid;
    in = m->inner;
    v = in->value;
    m->accum += v;
    in->value = 0;
}
