/*
 * probes/r_47ebb0/READABLE.c -- Clean C reconstruction of 0x0047ebb0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047ebb0..0x0047ebda (42 B code / 48 B span)
 * - Semantics: Clear an active slot at the given index in a container.
 *   If index < count and the slot's active field is nonzero, clears it,
 *   decrements activeCount, and returns 1. Otherwise returns 0.
 * - Layout: Container has count at +0x0C, activeCount at +0x10, Slot* at +0x18.
 *   Each Slot is 0x10 bytes with active int at +0x0C.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Slot {
    char pad0[0x0C];
    int active; /* +0x0C */
} Slot; /* stride 0x10 */

typedef struct Container {
    char pad0[0x0C];
    unsigned int count;  /* +0x0C */
    int activeCount;     /* +0x10 */
    char pad14[4];       /* +0x14 */
    Slot *slots;         /* +0x18 */
} Container;

int __fastcall t_47ebb0(Container *c, unsigned int index)
{
    if (index < c->count) {
        int *active = &c->slots[index].active;
        if (*active != 0) {
            *active = 0;
            c->activeCount--;
            return 1;
        }
    }
    return 0;
}
