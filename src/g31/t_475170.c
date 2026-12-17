/*
 * probes/r_475170/READABLE.c -- Clean C reconstruction of 0x00475170 (321 B code / 336 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00475170..0x004752c0 (TU 31, GAME region); 1 direct caller.
 * - Semantics: __fastcall Node_475170 *t_475170(List_475170 *list, unsigned int key,
 *   const unsigned char *name). Allocates (name[0] + 0x1a) zeroed bytes via
 *   LocalAlloc(LMEM_ZEROINIT, size), zeroes via memset, adds size to g_00546b4c,
 *   increments list->count, sets node->key = key, copies Pascal string
 *   (name[0] + 1 bytes) into node->name (+0x14), clears node link/aux fields, and
 *   inserts into the key-sorted circular doubly-linked list at list->head (or
 *   decrements list->count, calls LocalFree(node), and returns NULL on failure).
 * - Globals / IAT: g_00546b4c (allocated byte counter), g_004aa0a4 (LocalAlloc),
 *   g_004aa09c (LocalFree).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 336/336 B built, 0 differing bytes vs 321 B target code,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <stddef.h>

typedef void *(__stdcall *PFN_LocalAlloc)(unsigned int, unsigned int);
typedef void *(__stdcall *PFN_LocalFree)(void *);

typedef struct Node_475170 {
    struct Node_475170 *next;
    struct Node_475170 *prev;
    int f8;
    int fc;
    unsigned int key;
    unsigned char name[1];
} Node_475170;

typedef struct List_475170 {
    unsigned int count;
    Node_475170 *head;
} List_475170;

extern PFN_LocalAlloc g_004aa0a4;
extern PFN_LocalFree g_004aa09c;
extern unsigned int g_00546b4c;

extern void * __cdecl memset(void *, int, unsigned int);
extern void * __cdecl memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memset, memcpy)

Node_475170 * __fastcall t_475170(List_475170 *list, unsigned int key, const unsigned char *name)
{
    unsigned int size;
    Node_475170 *node;
    Node_475170 *head;
    Node_475170 *tail;
    unsigned int i;
    unsigned int count;

    size = (unsigned int)name[0] + 0x1a;
    node = (Node_475170 *)g_004aa0a4(0x40, size);
    if (!node) {
        return NULL;
    }

    memset(node, 0, size);
    g_00546b4c += size;
    list->count++;
    node->key = key;
    memcpy(node->name, name, (unsigned int)name[0] + 1);

    node->f8 = 0;
    node->next = NULL;
    node->prev = NULL;
    node->fc = 0;

    head = list->head;
    if (head == NULL) {
        list->head = node;
        return node;
    }

    if (head->key > node->key) {
        list->head = node;
        node->next = head;
        tail = head->prev ? head->prev : head;
        node->prev = tail;
        tail->next = node;
        head->prev = node;
        return node;
    }

    tail = head->prev;
    if ((tail == NULL && node->key > head->key) || node->key > tail->key) {
        Node_475170 *cur = tail ? tail : head;
        node->next = cur->next ? cur->next : cur;
        node->prev = cur;
        cur->next = node;
        cur->prev = cur->prev ? cur->prev : node;
        list->head->prev = node;
        return node;
    }

    count = list->count;
    for (i = 0; i < count; i++) {
        if (head->key > node->key) {
            node->next = head;
            node->prev = head->prev;
            head->prev->next = node;
            head->prev = node;
            return node;
        }
        head = head->next;
    }

    list->count = count - 1;
    g_004aa09c(node);
    return NULL;
}
