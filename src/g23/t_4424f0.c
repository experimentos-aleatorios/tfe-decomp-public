/*
 * probes/r_4424f0/READABLE.c -- Clean C reconstruction of PC.EXE 0x004424f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004424f0..0x004425d0 (211 B code / 224 B span), TU 23.
 * - Semantics: "self" owns a table of 0x1c-byte entries. Two helper queries
 *   (fn_434ac0 then fn_434a90) must both answer 100 for the global state word
 *   g_004b5788->flagsE4 to keep its "enabled" bit (0x200) set and its
 *   "disabled" bits (0x6) clear; otherwise the two roles are swapped.
 *   A per-entry 16-bit value is then stepped by 22 across the table and
 *   stored into every entry whose flag bit 0x10000000 is clear, while the
 *   entry words at +0x14 and +0x18 are cleared. Finally fn_4423d0(self, 0x10).
 * - Inputs: self->entries, self->count, self->field6, self->flags9.
 * - Outputs: g_004b5788->flagsE4, the entry table, self->field6.
 * - Structs: Entry (0x1c bytes), Obj4424f0 (the "self" object) and
 *   Global4B5788 (global state object reached through the g_004b5788 pointer).
 * - Callees: fn_434ac0, fn_434a90, fn_4423d0 (no IAT imports, no strings).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Entry {
    unsigned int f0;        /* +0x00 */
    unsigned int flags;     /* +0x04 */
    unsigned short value;   /* +0x08 */
    unsigned short padA;    /* +0x0a */
    unsigned int fC;        /* +0x0c */
    unsigned int f10;       /* +0x10 */
    unsigned int f14;       /* +0x14 */
    unsigned int f18;       /* +0x18 */
} Entry; /* sizeof == 0x1c */

typedef struct Obj4424f0 {
    Entry *entries;          /* 0x00 */
    unsigned char count;     /* 0x04 */
    unsigned char pad5;      /* 0x05 */
    unsigned char field6;    /* 0x06 */
    unsigned char pad7[2];   /* 0x07 */
    unsigned char flags9;    /* 0x09 */
} Obj4424f0;

typedef struct Global4B5788 {
    unsigned char pad[0xe4];
    unsigned int flagsE4;
} Global4B5788;

extern Global4B5788 *g_004b5788;
extern int __fastcall fn_434a90(void);
extern int __fastcall fn_434ac0(void);
extern void __fastcall fn_4423d0(Obj4424f0 *self, int param);

void __fastcall t_4424f0(Obj4424f0 *self)
{
    Entry *entries;
    Entry *e;
    int count;
    int value;
    Global4B5788 *g;
    int i;

    entries = self->entries;
    count = self->count;

    if (fn_434ac0() == 100 && fn_434a90() == 100) {
        g = g_004b5788;
        g->flagsE4 |= 0x200;
        g = g_004b5788;
        g->flagsE4 &= ~6u;
    } else {
        g = g_004b5788;
        g->flagsE4 &= ~0x200u;
        g = g_004b5788;
        g->flagsE4 |= 6u;
    }

    if (self->flags9 & 0x10) {
        value = (unsigned char)self->field6;
    } else {
        int step = (240 - count * 22) / 2;
        self->field6 = (unsigned char)step;
        value = step & 0xff;
    }

    if (count > 0) {
        e = entries;
        for (i = count; i > 0; i--) {
            unsigned int flags = e->flags;
            e->f18 = 0;
            e->f14 = 0;
            if ((flags & 0x10000000u) == 0) {
                e->value = (unsigned short)value;
            }
            e++;
            value += 22;
        }
    }

    fn_4423d0(self, 0x10);
}
