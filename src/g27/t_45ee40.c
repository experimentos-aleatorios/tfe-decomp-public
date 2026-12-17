/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ee40..0x0045ef60 (288 B code / 288 B span, 18 relocs, TU 27, GAME).
 * - Semantics: LS_FreeMemHeap block release (`__fastcall`, ECX=heap, EDX=ptr).
 *   When `g_00546b44 != 0`, decrements `g_00a86724`, subtracts `fn_45ee20(ptr)` from
 *   `g_00546b48`, and calls CRT `free(ptr)`. Otherwise updates the same accounting if
 *   `heap == g_004b6ae0`, walks the matching intrusive list (`state == 1 -> list1`
 *   sentinel `2`, `state == 2 -> list0` sentinel `1`), unlinks the `MemBlock` on match,
 *   or reports `"Ptr : 0x%lx"` via `fn_45b2b0(0x0d, msg)` if the sentinel is reached.
 * - BREAKTHROUGH (C2.EXE Stage-3 Volatile-Ring FSA + Post-RA Tail-Merge `0x402b6e`):
 *   Each unlink block resets the `0x435c37` volatile ring to `ecx`. Placing the unlink
 *   and scoped `char msg[0x34]` error handler inline inside both `case 1` and `case 2`
 *   places each unlink ahead of its error block during `0x42a8aa` (giving `ecx`/`edx`
 *   at both `sprintf`/`fn_45b2b0` sites), after which `0x402b6e` tail-merges the two
 *   unlink blocks into the single shared `0x45ef0f` sequence (288/288 B, 0 diff).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct MemBlock {
    int size;                 /* +0x00 */
    struct MemBlock *next;    /* +0x04 */
    struct MemBlock *prev;    /* +0x08 */
    int state;                /* +0x0c */
    int pad10;                /* +0x10 */
} MemBlock;                   /* 0x14-byte header preceding payload */

typedef struct MemHeap {
    int unknown0;             /* +0x00 */
    int mode;                 /* +0x04 */
    MemBlock *list0;          /* +0x08 */
    MemBlock *list1;          /* +0x0c */
} MemHeap;

extern int g_00546b44;
extern int g_00546b48;
extern int g_00a86724;
extern MemHeap *g_004b6ae0;
extern const char g_004b6bb0[];

extern int __fastcall fn_45ee20(void *self);
extern int __cdecl fn_45b2b0(int code, const char *text, ...);

void __fastcall t_45ee40(MemHeap *heap, void *ptr)
{
    MemBlock *node;
    MemBlock *cur;
    int expect;

    if (g_00546b44 != 0) {
        g_00a86724--;
        g_00546b48 -= fn_45ee20(ptr);
        free(ptr);
        return;
    }

    if (heap == g_004b6ae0) {
        g_00a86724--;
        g_00546b48 -= fn_45ee20(ptr);
    }

    node = (MemBlock *)((char *)ptr - sizeof(MemBlock));
    switch (node->state) {
    case 1:
        expect = 2;
        cur = heap->list1;
        for (;;) {
            if (node == cur) {
                cur->prev->next = cur->next;
                if (cur->next->state != expect) {
                    cur->next->prev = cur->prev;
                } else {
                    cur->next->next = cur->prev;
                }
                return;
            }
            cur = cur->next;
            if (cur->state == expect) {
                char msg[0x34];
                sprintf(msg, g_004b6bb0, ptr);
                fn_45b2b0(0x0d, msg);
                return;
            }
        }
    case 2:
        expect = 1;
        cur = heap->list0;
        for (;;) {
            if (node == cur) {
                cur->prev->next = cur->next;
                if (cur->next->state != expect) {
                    cur->next->prev = cur->prev;
                } else {
                    cur->next->next = cur->prev;
                }
                return;
            }
            cur = cur->next;
            if (cur->state == expect) {
                char msg[0x34];
                sprintf(msg, g_004b6bb0, ptr);
                fn_45b2b0(0x0d, msg);
                return;
            }
        }
    }
}
