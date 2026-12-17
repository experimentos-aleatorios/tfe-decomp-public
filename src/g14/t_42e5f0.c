/*
 * probes/r_42e5f0/READABLE.c -- Clean C reconstruction of 0x0042e5f0 (102 B + 10 B align = 112 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e5f0..0x0042e656 (TU 14, GAME).
 * - Semantics: Given an owner (ecx) and an index (edx), looks up a slot in g_00a37774
 *   (stride 0x0c). Returns early if idx == 0, or if the slot's 16-bit flags (at +8)
 *   lack bit 0 or bit 1. Otherwise iterates the 24-entry array g_00a37260 (stride 0x14),
 *   calling fn_42e5c0(0, i) for each entry whose active field (at +0x0c) is nonzero,
 *   whose ptr (at +0x00) is non-null and has bit 1 set at byte +8, whose ptr equals
 *   the slot, and (when owner != 0) whose owner (at +0x04) equals owner.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 102/102 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry {
    void *ptr;
    int owner;
    unsigned char pad8[4];
    short active;
    unsigned char pad14[6];
} Entry; /* sizeof == 0x14 */

typedef struct Slot {
    unsigned char pad0[8];
    unsigned short flags;
    unsigned char pad10[2];
} Slot; /* sizeof == 0x0c */

extern Entry g_00a37260[24];
extern Slot g_00a37774[];

extern void __fastcall fn_42e5c0(int a, int b);

void __fastcall t_42e5f0(int owner, int idx)
{
    int i;

    if (idx == 0)
        return;

    if (!(g_00a37774[idx].flags & 0x0001))
        return;
    if (!(g_00a37774[idx].flags & 0x0002))
        return;

    for (i = 0; i < 24; i++) {
        Entry *e = &g_00a37260[i];
        if (e->active == 0)
            continue;
        if (e->ptr == 0)
            continue;
        if (!(((unsigned char *)e->ptr)[8] & 0x02))
            continue;
        if (e->ptr != &g_00a37774[idx])
            continue;
        if (owner != 0 && e->owner != owner)
            continue;
        fn_42e5c0(0, i);
    }
}
