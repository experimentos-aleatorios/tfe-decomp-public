/*
 * probes/r_40fd90/cand.c -- Clean C reconstruction of 0x0040fd90 (70 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040fd90..0x0040fdd6 (TU 0, 70 B code + 10 B align = 80 B).
 * - Semantics: If b->flags has 0x40000 set, scan b->entries[0..b->count-1] for an
 *   entry with kind==0x46 and val matching the stack arg; if found, set a->flags |= 0x04000000.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Entry {
    short kind;
    short pad2;
    short val;
    short pad6;
} Entry;

typedef struct B {
    unsigned char pad0[3];
    unsigned char count;
    unsigned char pad4[4];
    int flags;
    int fieldC;
    int field10;
    Entry *entries;
} B;

typedef struct A {
    unsigned char pad[0x28];
    int flags;
} A;

void __fastcall t_40fd90(A *a, B *b, short val)
{
    int i;
    int n;

    if (!(b->flags & 0x40000))
        return;
    i = 0;
    n = (unsigned char)b->count;
    if (n <= 0)
        return;
    while (i < n) {
        Entry *p = &b->entries[i];
        if (p->kind == 0x46 && p->val == val) {
            a->flags |= 0x04000000;
            return;
        }
        i++;
    }
}
