#include <stdlib.h>
#include <string.h>
/*
 * probes/r_47ebe0/cand.c -- Clean C reconstruction of 0x0047ebe0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047ebe0 (238 B code / 240 B span, TU 81, GAME).
 * - Semantics: Ensure a 16-byte-stride arena entry is placed. Returns 1 when
 *   the entry is already placed or is successfully placed, else 0. Placement
 *   aligns the cursor to 8 bytes, may fall back to the arena base, invalidates
 *   overlapping live entries, updates the cursor and calls fn_47e3f0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct BufEntry {
    int field_00;
    int offset;
    unsigned int size;
    int active;
} BufEntry;

typedef struct BufArena {
    int field_00;
    unsigned int base;
    unsigned int end;
    unsigned int count;
    unsigned int pad_10;
    unsigned int cursor;
    BufEntry *entries;
} BufArena;

extern void __stdcall fn_47e3f0(int a, unsigned int b, unsigned int c, int d);

int __fastcall t_47ebe0(BufArena *arena, unsigned int index)
{
    unsigned int i;
    BufEntry *entry;
    unsigned int offset;
    unsigned int newEnd;

    if (index >= arena->count)
        return 0;

    entry = &arena->entries[index];
    if (entry->active == 0)
        return 0;

    if (entry->offset == -1) {
        if ((arena->end - arena->base) < entry->size)
            return 0;

        offset = arena->cursor;
        if (offset != 0xFFFFFFFFu) {
            offset = (offset + 7u) & ~7u;
            newEnd = offset + entry->size;
            if (newEnd > arena->end) {
                offset = arena->base;
                newEnd = offset + entry->size;
            }
            for (i = 0; i < arena->count; i++) {
                BufEntry *e = &arena->entries[i];
                if (e->active != 0 && e->offset != -1) {
                    if ((unsigned int)e->offset < newEnd &&
                        (unsigned int)e->offset + e->size > offset)
                        e->offset = -1;
                }
            }
        } else {
            offset = arena->base;
            newEnd = offset + entry->size;
        }

        entry->offset = (int)offset;
        arena->cursor = newEnd;
        fn_47e3f0(arena->field_00, offset, 3, entry->field_00);
    }

    return 1;
}
