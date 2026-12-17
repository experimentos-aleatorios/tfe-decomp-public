/*
 * probes/r_436860/READABLE.c -- Clean C reconstruction of 0x00436860 (94 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00436860..0x004368c0 (TU 18, GAME).
 * - Semantics: For g_004b59c8[idx], clears bit 0 on flags (+4) of each 0x1C-stride element
 *   in elems[0..count-1], clears f0e, masks f09 with 0x3F, clears f07, sets bit 0 on
 *   elems[0].flags, and returns idx + 0x2A.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct SlotElem {
    unsigned char pad0[4];
    unsigned int flags; /* +0x04 */
    unsigned char pad8[0x14];
} SlotElem; /* 0x1C */

typedef struct Slot16 {
    SlotElem *elems;     /* +0x00 */
    unsigned char count; /* +0x04 */
    unsigned char pad5[2];
    unsigned char f07;   /* +0x07 */
    unsigned char pad8;
    unsigned char f09;   /* +0x09 */
    unsigned char padA[4];
    unsigned short f0e;  /* +0x0E */
} Slot16; /* 0x10 */

extern Slot16 g_004b59c8[];

int __fastcall t_436860(int idx)
{
    int i;
    SlotElem *e;

    i = g_004b59c8[idx].count;
    e = g_004b59c8[idx].elems;
    if (i > 0) {
        do {
            e->flags &= ~1u;
            e++;
        } while (--i);
    }
    g_004b59c8[idx].f0e = 0;
    g_004b59c8[idx].f09 &= 0x3Fu;
    g_004b59c8[idx].f07 = 0;
    g_004b59c8[idx].elems->flags |= 1u;
    return idx + 0x2A;
}
