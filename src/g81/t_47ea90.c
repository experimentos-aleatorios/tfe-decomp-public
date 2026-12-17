/*
 * probes/r_47ea90/READABLE.c -- Clean C reconstruction of 0x0047ea90
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047ea90..0x0047eabe (46 B code, 48 B span).
 * - Semantics: Resets a container's active index/count field (+0x10) to 0,
 *   iterates over `count` (+0x0C) entries in `entries` (+0x18) clearing each
 *   entry's field +0x0C (stride 0x10), then sets field +0x14 to -1.
 *   The loop re-reads `count` from the object each iteration, matching the
 *   original control flow. `this` in ECX (__fastcall).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct R47Entry {
    unsigned char pad0[0x0C];
    int fieldC;
} R47Entry; /* sizeof >= 0x10, stride 0x10 */

typedef struct R47Container {
    unsigned char pad0[0x0C];
    unsigned int count;       /* +0x0C */
    unsigned int active;      /* +0x10 */
    int field14;              /* +0x14 */
    R47Entry *entries;        /* +0x18 */
} R47Container;

void __fastcall t_47ea90(R47Container *self)
{
    unsigned int i;
    unsigned int count;

    count = self->count;
    i = 0;
    self->active = 0;
    while (i < count) {
        self->entries[i].fieldC = 0;
        i++;
        count = self->count;
    }
    self->field14 = -1;
}
