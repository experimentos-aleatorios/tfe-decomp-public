/*
 * probes/r_492f60/READABLE.c -- Clean C reconstruction of PC.EXE 0x00492f60
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00492f60..0x00492ffb (157 B code / 160 B span), TU 100 (GAME).
 * - Exported name: t_492f60 -- void __fastcall t_492f60(Allocator *self, int index,
 *   unsigned int size); returns a pointer to the payload of a freshly allocated
 *   pool block (block + 12), or NULL semantics of the pool allocator on failure.
 * - Semantics:
 *   * rejects sizes above 0xFFE4 via fn_492f40(self, 3);
 *   * rounds the requested size up to a multiple of 8 (size += 8 - (size & 7));
 *   * rejects a pool index outside 0..1: the allocator's vtable record gets
 *     code = 12 and param = index, then the vtable's report entry is called;
 *   * allocates size + 12 bytes via fn_496850, reporting error 4 when that
 *     allocation fails;
 *   * accounts size + 12 in pool->totalAllocated, pushes the new block on
 *     pool->lists[index] (next / size / field_8 = 0) and hands back block + 12.
 * - Structs: MemBlock (next, size, field_8), MemPool (lists[2], totalAllocated),
 *   Allocator (vtbl, pool), AllocatorVtbl (report, code, param).
 * - Callees: fn_492f40 (0x00492f40, error reporting), fn_496850 (0x00496850, allocation).
 * - No globals, no IAT imports, no string literals.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct MemBlock {
    struct MemBlock *next; /* +0x00 */
    unsigned int size;     /* +0x04 */
    int field_8;           /* +0x08 */
} MemBlock;

typedef struct MemPool {
    unsigned char pad0[0x38];
    MemBlock *lists[2];          /* +0x38 */
    unsigned char pad40[8];
    unsigned int totalAllocated; /* +0x48 */
} MemPool;

typedef struct Allocator Allocator;

typedef struct AllocatorVtbl {
    void (*report)(Allocator *self); /* +0x00 */
    unsigned char pad4[0x10];
    int code;   /* +0x14 */
    int param;  /* +0x18 */
} AllocatorVtbl;

struct Allocator {
    AllocatorVtbl *vtbl; /* +0x00 */
    MemPool *pool;       /* +0x04 */
};

extern void __fastcall fn_492f40(Allocator *self, int code);
extern MemBlock *__fastcall fn_496850(Allocator *self, unsigned int size);

void *__fastcall t_492f60(Allocator *self, int index, unsigned int size)
{
    MemPool *pool;
    MemBlock *block;
    unsigned int rem;
    int savedIndex;

    savedIndex = index;
    pool = self->pool;
    if (size > 0xFFE4u) {
        fn_492f40(self, 3);
    }

    rem = size & 7;
    if (rem > 0u) {
        size += 8 - rem;
    }

    if (index < 0 || index >= 2) {
        self->vtbl->code = 12;
        self->vtbl->param = index;
        self->vtbl->report(self);
    }

    block = fn_496850(self, size + 12);
    if (block == 0) {
        fn_492f40(self, 4);
    }

    pool->totalAllocated += size + 12;
    block->next = pool->lists[savedIndex];
    block->size = size;
    block->field_8 = 0;
    pool->lists[savedIndex] = block;
    return (void *)((char *)block + 12);
}
