/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00475020..0x00475110 (TU 31, 227 B code / 240 B span).
 * - Semantics: Walks 18-byte COFF symbol records, inserts external symbols via fn_475170,
 *   and computes adjacent node gaps.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>
#include <string.h>
#pragma intrinsic(memset, strlen)
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Item { u8 pad0[8]; u32 d08; short w0c; u8 pad0e[2]; u8 type; u8 count; } Item;
typedef struct Node { struct Node *next; u32 pad04; u32 gap; u32 pad0c; u32 val10; } Node;
typedef struct Obj { u32 count; Node *head; u32 base; u32 pad0c; u32 pad10; u32 pad14; u32 pad18; u32 pad1c; } Obj;
extern void __fastcall fn_475110(Item *item, void *ctx, char *out);
extern Node *__fastcall fn_475170(Obj *obj, u32 key, unsigned char *name);
int __fastcall t_475020(Obj *obj, void *ctx, Item *items, u32 count, u32 base)
{
    u32 idx;
    void *saved_ctx;
    Item *cur;
    cur = items;
    saved_ctx = ctx;
    memset(obj, 0, 0x20);
    obj->base = base;
    idx = 0;
    if (count > 0) {
        do {
            Item *it = cur;
            cur = (Item *)((char *)cur + 0x12);
            if (it->type == 2 && it->w0c > 0) {
                char buf[0x100];
                unsigned char *namep;
                u32 len;
                u32 basev;
                u32 key;
                fn_475110(it, saved_ctx, buf + 1);
                namep = (unsigned char *)buf;
                len = (u32)strlen(buf + 1);
                basev = obj->base;
                key = it->d08;
                key += basev;
                namep[0] = (unsigned char)len;
                fn_475170(obj, key, namep);
            }
            {
                u32 c = it->count;
                if (c != 0) {
                    u32 scaled = c * 9;
                    cur = (Item *)((char *)cur + scaled * 2);
                    idx += c;
                }
            }
            idx++;
        } while (idx < count);
    }
    {
        u32 j;
        Node *node;
        node = obj->head;
        for (j = 0; j < obj->count; node = node->next) {
            u32 next_j = j + 1;
            if (next_j < obj->count) {
                node->gap = node->next->val10 - node->val10;
            }
            j = next_j;
        }
    }
    return 1;
}
