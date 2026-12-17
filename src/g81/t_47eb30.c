/*
 * probes/r_47eb30/READABLE.c -- Clean C reconstruction of 0x0047eb30
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047eb30..0x0047ebb0 (118 B code / 128 B span, TU 81).
 * - Semantics: Finds a free slot in a pool of 16-byte entries. If the pool is
 *   full (count == capacity) returns -1. Scans entries for active==0; if found,
 *   stores the descriptor, sets field4=-1, calls fn_47e110 with descriptor's four
 *   DWORD fields, stores the returned handle, marks the slot active, increments
 *   count, and returns the slot index. Returns -1 if no free slot.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (128 B, differing=0, 1 reloc), verify.py PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

typedef struct SlotDesc {
    int field0;
    int field4;
    int field8;
    int fieldC;
} SlotDesc;

typedef struct SlotEntry {
    SlotDesc *desc;
    int field4;
    int handle;
    int active;
} SlotEntry;

typedef struct SlotPool {
    char pad0[0x0C];
    unsigned int capacity;
    unsigned int count;
    char pad14[4];
    SlotEntry *entries;
} SlotPool;

extern int __stdcall fn_47e110(int a, int b, int c, int d);

int __fastcall t_47eb30(SlotPool *pool, SlotDesc *desc)
{
    unsigned int i;
    int idx;

    if (pool->count == pool->capacity)
        return -1;

    idx = -1;
    for (i = 0; i < pool->capacity; i++) {
        if (pool->entries[i].active == 0) {
            idx = (int)i;
            break;
        }
    }

    if (idx != -1) {
        SlotEntry *entry = &pool->entries[idx];
        entry->desc = desc;
        entry->field4 = -1;
        entry->handle = fn_47e110(desc->field0, desc->field4, desc->field8, desc->fieldC);
        entry->active = 1;
        pool->count++;
    }

    return idx;
}
