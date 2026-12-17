/*
 * src/g00/t_418b80.c -- Clean C reconstruction of 0x00418b80 (138 B + 6 B align = 144 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00418b80..0x00418c0f (TU 11, GAME region).
 * - Semantics: If outer->flags has bit 0x10, fetch inner = outer->inner; ebp = inner->flags & 0x20 ? 0x10000 : 0.
 *   If inner->flags has high bit 0x80000000: require inner->flag2 & 0x0c; iterate inner->count entries
 *   (unsigned shorts at inner->arr), calling fn_434de0(g_4c6560, ebp, entry) with ecx = g_4c6560
 *   loaded each iteration. Otherwise (no high bit): iterate inner->count entries the same way.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Inner {
    unsigned char pad0[0x24];
    unsigned int flags;
    unsigned char pad1[0x2c - 0x28];
    unsigned char flag2;
    unsigned char count;
    unsigned char pad2[0x32 - 0x2e];
    unsigned short arr[1];
} Inner;

typedef struct Outer {
    Inner *inner;
    unsigned char flags;
} Outer;

extern void *g_4c6560;
extern void __fastcall fn_434de0(void *a, int b, int c);

void __fastcall t_418b80(Outer *self)
{
    unsigned char al;
    Inner *si;
    unsigned int eax;
    int ebp = 0;
    int edi;
    unsigned short *p;

    al = self->flags;
    if (!(al & 0x10))
        return;

    si = self->inner;
    eax = si->flags;
    if (eax & 0x20)
        ebp = 0x10000;

    if (eax & 0x80000000) {
        if (!(si->flag2 & 0x0c))
            return;
        al = si->count;
        edi = 0;
        if (al <= 0)
            return;
        p = si->arr;
        do {
            fn_434de0(g_4c6560, ebp, *p);
            edi++;
            p++;
        } while (edi < si->count);
    } else {
        al = si->count;
        edi = 0;
        if (al <= 0)
            return;
        p = si->arr;
        do {
            fn_434de0(g_4c6560, ebp, *p);
            edi++;
            p++;
        } while (edi < si->count);
    }
}
