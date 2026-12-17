#include <stdio.h>
/*
 * probes/r_40dd90/cand.c
 */
typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct Obj {
    unsigned char pad0[0x30];
    Node *nodes[108];
    short count;
    unsigned char arr0[2];
    unsigned char arr1[2];
    unsigned char arr2[2];
} Obj;

void __fastcall t_40dd90(Obj *obj)
{
    short n;
    int i;
    Node *esi;
    Node *edi;
    unsigned char a, b, c;
    Node *edx;
    n = obj->count;
    if (n == 0) goto done;
    i = n - 1;
    if (i < 0) goto store;
    do {
        a = i[obj->arr0];
        esi = obj->nodes[a];
        c = i[obj->arr2];
        edi = obj->nodes[c];
        b = i[obj->arr1];
        edx = obj->nodes[b];
        i--;
        edx->prev = 0;
        esi->next = edi;
        edi->prev = esi;
    } while (i >= 0);
store:
    obj->count = 0;
done:
    return;
}
