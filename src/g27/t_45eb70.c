#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045eb70..0x0045ec00 (GAME / TU 27), 137 B code / 144 B span.
 * - Semantics: LS_GetMaxAllocSize -- returns 0x04000000 when g_00546b44 is set;
 *   otherwise scans the upward block list (sentinel type 1), the middle free space
 *   between both lists, and the downward block list (sentinel type 2) to return the
 *   largest contiguous free gap (excluding sizeof(Node) == 0x14 headers).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: `std5_math` sets C2 symbol IDs for loop 1 + middle gap, and
 *   un-cached `cur->next->size` in loop 2 matches `mov ebp,[edx]; sub ecx,edx; sub ecx,ebp`.
 */

extern int g_00546b44;

typedef struct Node {
    int size;
    struct Node *next;
    int field8;
    int type;
    int field10;
} Node; /* sizeof == 0x14 */

typedef struct Heap {
    int total;
    int field4;
    Node *start;
    Node *end;
} Heap;

int __fastcall t_45eb70(Heap *self)
{
    int max = 0;
    Node *cur, *next, *end;
    int gap;

    if (g_00546b44)
        return 0x04000000;

    for (cur = self->start; cur->next->type != 1; cur = cur->next) {
        next = cur->next;
        gap = (int)next - cur->size - (int)cur - (int)sizeof(Node);
        if (gap > max)
            max = gap;
    }

    next = cur->next;
    end = self->end;
    gap = (int)next - cur->size + self->total - (int)cur - (int)end + (int)self->start - 2 * (int)sizeof(Node);
    if (gap > max)
        max = gap;

    for (cur = end; cur->next->type != 2; cur = cur->next) {
        gap = (int)cur - (int)cur->next - cur->next->size - (int)sizeof(Node);
        if (gap > max)
            max = gap;
    }

    return max;
}
