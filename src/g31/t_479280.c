/*
 PORT NOTES:
 Target: 0x00479280, 128B span, __fastcall (ecx=this, edx unused, 1 stack arg), ret 4.
 Node { void *ptr@0; int size@4; Node *next@8; }, Alloc { pad[8]; Node *head@8; }
 Shrinks a block in the free list, merging/discarding on exact fit.
 */
#include <stddef.h>

typedef struct Node { void *ptr; int size; struct Node *next; } Node;
typedef struct Alloc { char pad0[8]; Node *head; } Alloc;
extern void __cdecl fn_49d450(void *);

void *__fastcall t_479280(Alloc *this, void *_edx, int size)
{
    Node *prev = this->head, *cur = prev, *head = this->head;
    void *ret;

    while (cur != 0 && cur->size < size) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == 0)
        return 0;
    ret = cur->ptr;
    if (cur == head) {
        if (cur->size == size) {
            this->head = cur->next;
            fn_49d450(head);
        } else {
            cur->size -= size;
            cur->ptr = (char *)cur->ptr + size;
        }
        return ret;
    }
    if (cur->size == size) {
        prev->next = cur->next;
        fn_49d450(cur);
    } else {
        cur->size -= size;
        cur->ptr = (char *)cur->ptr + size;
    }
    return ret;
}
