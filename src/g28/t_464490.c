#include <windows.h>
#include <ddraw.h>
/*
 * probes/r_464490/cand.c -- Clean C reconstruction of 0x00464490
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464490 (TU 28, GAME).
 * - Semantics: Bounds-check an index into a 0xEC-stride table at this+0x2C,
 *   clamp a copy count from the referenced object's +0xE8 field against a max,
 *   copy count 12-byte records from object+0x28 to dst, store count to *outCount.
 *   Returns 1 on success, 0 on invalid index / null entry.
 * - Signature: __fastcall with dummy EDX (MSVC thiscall-like: ECX=this, 4 stack
 *   args, ret 0x10).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Vec12 {
    int x;
    int y;
    int z;
} Vec12; /* sizeof 0x0C */

typedef struct EntryObj {
    char pad0[0x28];
    Vec12 items[1]; /* variable length, at +0x28 */
    char pad2C[0xE8 - 0x28 - 0x0C];
    int count;      /* +0xE8 */
} EntryObj;

typedef struct TableEntry {
    EntryObj *obj;      /* +0x00 */
    char pad4[0xEC - 4];
} TableEntry; /* sizeof 0xEC */

typedef struct Container {
    char pad0[0x2C];
    TableEntry entries[1]; /* +0x2C, stride 0xEC */
    char padX[0x3C8 - 0x2C - 0xEC];
    int entryCount;        /* +0x3C8 */
} Container;

int __fastcall t_464490(Container *self, void *edx_dummy, int idx, Vec12 *dst, int *outCount, int maxCount)
{
    TableEntry *entry;
    EntryObj *obj;
    int count;
    int i;

    (void)edx_dummy;

    if (idx >= 0 && idx < self->entryCount)
    {
        entry = &self->entries[idx];
        obj = entry->obj;
        if (obj != 0)
        {
            count = obj->count;
            if (count > maxCount)
                count = maxCount;

            for (i = 0; i < count; i++)
                dst[i] = entry->obj->items[i];

            *outCount = count;
            return 1;
        }
    }
    return 0;
}
