/*
 * probes/r_477f80/cand.c -- Clean C reconstruction of 0x00477f80
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477f80..0x00477ff0 (105 B code / 112 B span, TU 31, GAME).
 * - Semantics: Searches the g_007bce4c linked list for a node with matching
 *   handle. If found and fn_47ebb0(g_007a0844, node->handle) returns nonzero,
 *   unlinks the node from the list, frees node->tex and the node via fn_45ee00,
 *   and returns 1. Returns 0 on not-found or fn_47ebb0 failure.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Dst477e50 Dst477e50;

typedef struct Node477e50 {
    Dst477e50 *tex;
    int handle;
    struct Node477e50 *next;
} Node477e50;

typedef struct Slot Slot;

typedef struct Container {
    char pad0[0x0C];
    unsigned int count;
    int activeCount;
    char pad14[4];
    Slot *slots;
} Container;

extern int g_007a0844;
extern Node477e50 *g_007bce4c;
extern void __fastcall fn_45ee00(void *self);
extern int __fastcall fn_47ebb0(Container *c, unsigned int index);

int __fastcall t_477f80(int handle)
{
    Node477e50 *cur;
    Node477e50 *prev;

    prev = 0;
    cur = g_007bce4c;
    while (cur != 0) {
        if (cur->handle == handle) {
            if (fn_47ebb0((Container *)g_007a0844, (unsigned int)cur->handle)) {
                if (prev != 0) {
                    prev->next = cur->next;
                }
                if (cur == g_007bce4c) {
                    g_007bce4c = cur->next;
                }
                fn_45ee00(cur->tex);
                fn_45ee00(cur);
                return 1;
            }
            return 0;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}
