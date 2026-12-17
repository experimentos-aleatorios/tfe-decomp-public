/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ec10..0x0045ee00 (TU 27, GAME, 486 B code / 496 B span).
 * - Semantics: LS_GetMemHeap arena allocator (`__fastcall`, ECX=heap/selector, EDX=size).
 *   When `g_00546b44 != 0`, delegates directly to CRT `malloc` and tracks accounting via
 *   `g_00a86724`/`g_00546b48`/`fn_45ee20`. Otherwise clamps `sel <= 8` to default heap
 *   `g_004b6ae0`, rounds `need = (size + 0xf) & ~0xf`, checks free capacity via
 *   `fn_45eb70`, and allocates a 0x14-byte-header `MemBlock` on either the grow-up
 *   (`mode == 0`, `list0`) or grow-down (`mode == 1`, `list1`) intrusive free list.
 * - BREAKTHROUGH (C2.EXE Stage-2 Promotion + SIB Order): Keeping `off = a->size`
 *   in a local declared before `a` and referencing it twice before `blk->state = 2` gives
 *   `ben = 4 > 0` so `0x416e6a` promotes both `case 0` loads (`0x45ed92`, `0x45edbe`) to
 *   `GLOBAL_PREG ecx`, dissolving the Stage-3 `0x435c37` volatile-ring paradox and
 *   ordering SIB `[eax+ecx*1+0x14]` identically (`0` diff, 20 relocs).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct MemBlock {
    int size;                 /* +0x00 payload size, multiple of 16 */
    struct MemBlock *next;    /* +0x04 */
    struct MemBlock *prev;    /* +0x08 */
    int state;                /* +0x0c */
    int pad10;                /* +0x10 */
    unsigned char data[4];    /* +0x14 payload */
} MemBlock;

typedef struct MemHeap {
    int unknown0;             /* +0x00 */
    int mode;                 /* +0x04: 0 = grow up, 1 = grow down */
    MemBlock *list0;          /* +0x08 */
    MemBlock *list1;          /* +0x0c */
} MemHeap;

extern int g_00546b44;
extern int g_00546b48;
extern MemHeap *g_004b6ae0;
extern int g_00a86724;

extern const char g_004b6ae4[];
extern const char g_004b6b70[];
extern const char g_004b6b98[];

extern int __cdecl fn_45b2b0(int code, const char *text, ...);
extern unsigned int __fastcall fn_45eb70(MemHeap *heap);
extern int __fastcall fn_45ee20(void *self);

void *__fastcall t_45ec10(unsigned int sel, int size)
{
    void *result;
    char msg[0x50];
    int need;
    int total;
    int gap;
    int off;
    MemHeap *heap;
    MemBlock *a;
    MemBlock *b;
    MemBlock *blk;
    int mode;

    if (g_00546b44 != 0) {
        blk = (MemBlock *)malloc(size);
        if (blk == (MemBlock *)0) {
            fn_45b2b0(0xc, g_004b6b98, size);
            return (void *)0;
        }
        g_00a86724++;
        g_00546b48 += fn_45ee20(blk);
        return blk;
    }

    if (sel <= 8)
        sel = (unsigned int)g_004b6ae0;
    if (sel == (unsigned int)g_004b6ae0) {
        g_00a86724++;
        g_00546b48 += size;
    }
    if (size == 0)
        fn_45b2b0(0xc, g_004b6b70);

    need = (size + 0xf) & ~0xf;
    total = need + 0x14;
    heap = (MemHeap *)sel;
    if ((unsigned int)total > fn_45eb70(heap)) {
        sprintf(msg, g_004b6ae4, need);
        fn_45b2b0(0xc, msg);
        return (void *)0;
    }

    mode = heap->mode;
    switch (mode) {
    case 0:
        a = heap->list0;
        for (;;) {
            if (a->next->state == 1) {
                off = a->size;
                ((MemBlock *)(a->data + off))->size = need;
                blk = (MemBlock *)(a->data + off);
                blk->state = 2;
                goto tail_link;
            }
            {
                MemBlock *n = a->next;
                gap = (int)n - (int)a - a->size - 0x14;
            }
            if (gap >= total) {
                off = a->size;
                ((MemBlock *)(a->data + off))->size = need;
                blk = (MemBlock *)(a->data + off);
                blk->state = 2;
                b = a->next;
                blk->next = b;
                b->prev = blk;
                blk->prev = a;
                a->next = blk;
                result = blk->data;
                break;
            }
            a = a->next;
        }
        break;
    case 1:
        a = heap->list1;
        for (;;) {
            if (a->next->state == 2) {
                blk = (MemBlock *)((char *)a - need - 0x14);
                blk->size = need;
                blk->state = 1;
                goto tail_link;
            }
            gap = (int)a - (int)a->next - a->next->size - 0x14;
            if (gap >= total) {
                blk = (MemBlock *)((char *)a - need - 0x14);
                blk->size = need;
                blk->state = 1;
                b = a->next;
                blk->prev = a;
                blk->next = b;
                b->prev = blk;
                a->next = blk;
                result = blk->data;
                break;
            }
            a = a->next;
        }
        break;
    }
finish:
    return result;
tail_link:
    b = a->next;
    blk->prev = a;
    blk->next = b;
    b->next = blk;
    a->next = blk;
    result = blk->data;
    goto finish;
}
