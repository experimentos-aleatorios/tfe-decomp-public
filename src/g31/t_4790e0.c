/*
 * src/g31/t_4790e0.c -- Clean C++ reconstruction of 0x004790e0 (TU 31, GAME).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004790e0..0x00479280 (402 B code / 416 B span, 6 relocs).
 * - Semantics: FreeList::Free(int addr, int size) -- logs "No more supported", then
 *   inserts [addr, addr+size) into sorted singly-linked free list at this->head,
 *   coalescing adjacent preceding/succeeding FreeNode ranges (new/delete CRT).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" {
extern const char g_004bdf64[];
extern void __cdecl fn_45b2b0(int level, const char *msg);
}

struct FreeNode {
    int addr;
    int size;
    FreeNode *next;

    FreeNode(int a, int s) {
        addr = a;
        size = s;
        next = 0;
    }
};

struct FreeList {
    int pad0;
    int pad4;
    FreeNode *head;

    void t_4790e0(int addr, int size);
};

void FreeList::t_4790e0(int addr, int size)
{
    int end = addr + size;
    fn_45b2b0(0, g_004bdf64);
    FreeNode *prev = head;
    FreeNode *cur = prev;

    while (cur != 0 && cur->addr < addr) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == prev) {
        if (head == 0) {
            head = new FreeNode(addr, size);
        } else if (end == head->addr) {
            head->addr = addr;
            head->size += size;
        } else {
            FreeNode *old = head;
            head = new FreeNode(addr, size);
            head->next = old;
        }
        return;
    }

    if (prev->addr + prev->size == addr) {
        prev->size += size;
        if (cur != 0 && end == cur->addr) {
            prev->next = cur->next;
            prev->size += cur->size;
            delete cur;
        }
        return;
    }

    if (cur != 0 && end == cur->addr) {
        cur->addr -= size;
        cur->size += size;
        return;
    }

    prev->next = new FreeNode(addr, size);
    prev->next->next = cur;
}
