/*
 * probes/r_45e8c0/cand.c -- Clean C reconstruction of 0x0045e8c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045e8c0..0x0045e9e7 (295 B code / 304 B span, TU 27).
 * - Semantics: LS_GetHeap(). Fails with (void*)-1 when the heap system is
 *   already up (g_00546b44), warns about a zero-byte request, scans the fixed
 *   200-slot heap table at g_00a84700 for the first unused slot (magic == 0),
 *   rounds the request up to a 32-byte block plus a 32-byte header frame, asks
 *   fn_476ce0(slotIndex, size) for the raw block, then links two 16-byte
 *   sentinel nodes (bottom "free", top "end-of-heap") around it. Failures are
 *   reported through fn_45b2b0; the last raw allocation is cached in
 *   g_00546b40.
 * - Returns: the heap slot, NULL when the block could not be allocated, or
 *   (void*)-1 when the heap system is already initialized.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct HeapNode {
    struct HeapNode *next; /* +0x00 */
    struct HeapNode *prev; /* +0x04 */
    long size;             /* +0x08 */
    long type;             /* +0x0c: 1 = end marker, 2 = free marker */
} HeapNode; /* sizeof == 0x10 */

typedef struct HeapSlot {
    long totalSize;        /* +0x00 bytes reserved for this heap */
    long usedSize;         /* +0x04 */
    HeapNode *base;        /* +0x08 lowest sentinel node */
    HeapNode *top;         /* +0x0c highest sentinel node */
    long magic;            /* +0x10 'PAEH', 0 => slot unused */
    long pad[3];           /* +0x14 */
} HeapSlot; /* sizeof == 0x20 */

extern long g_00546b44;
extern void *g_00546b40;
extern HeapSlot g_00a84700[200];

extern const char g_004b6ae4[];
extern const char g_004b6aec[];
extern const char g_004b6b00[];

extern void __cdecl fn_45b2b0(int code, const char *msg);
extern void *__fastcall fn_476ce0(int index, unsigned int size);
extern int __cdecl sprintf(char *buf, const char *fmt, ...);

HeapSlot *__fastcall t_45e8c0(unsigned int size)
{
    char buf[256];
    HeapNode *base;
    HeapSlot *slot;
    int i;

    if (g_00546b44 != 0) {
        return (HeapSlot *)-1;
    }

    if (size == 0) {
        fn_45b2b0(12, g_004b6b00);
    }

    for (i = 0; i < 200; i++) {
        if (g_00a84700[i].magic == 0) {
            break;
        }
    }

    if (i == 200) {
        fn_45b2b0(12, g_004b6aec);
    }

    slot = &g_00a84700[i];
    size = (size + 0x1f) & ~0x1fu;
    size = size + 0x20;
    base = (HeapNode *)fn_476ce0(i, size);
    g_00546b40 = base;
    if (base == 0) {
        sprintf(buf, g_004b6ae4, size);
        fn_45b2b0(11, buf);
        return 0;
    }

    base = (HeapNode *)(((unsigned long)base + 0x0f) & ~0x0ful);

    slot->usedSize = 0;
    slot->magic = 0x48454150;
    slot->totalSize = size;
    slot->top = (HeapNode *)((char *)base + size - 0x24);
    slot->top->next = 0;
    slot->top->size = 0;
    slot->top->type = 1;
    slot->base = base;
    slot->base->next = 0;
    slot->base->size = 0;
    slot->base->type = 2;
    slot->top->prev = slot->base;
    slot->base->prev = slot->top;

    return slot;
}
