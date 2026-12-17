/*
 * src/game/t_4338e0.c -- Clean C reconstruction of 0x004338e0 (364 B code, 368 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004338e0..0x00433a50 (GAME / TU 16, leaf function, 3 callers).
 * - Prototype: void t_4338e0(Flags *f, Node *n, int on, int clr, int test)
 *     f    (ecx) -> global flag table; `bits` is a 256-entry short array at offset 0xee,
 *                   indexed by a node's `slot` byte.
 *     n    (edx) -> root node of a small scene/scene-graph style tree.
 *     on   (stack[esp+0x40]... i.e. first stack arg) -> value OR-ed into the slot bits.
 *     clr  -> mask of bits cleared (`bits &= ~clr`) before the OR.
 *     test -> mask tested first; when non-zero overlap with the current slot bits the
 *             whole update is skipped (the "already set" early-out).
 * - Semantics: depth-first walk of the sibling/child tree (explicit LIFO stack of
 *   node pointers, so no recursion).  For the root, the update is only performed when
 *   the root has both a slot id and a child; the walk itself then starts at root->next.
 *   Every visited node with a non-zero slot gets `bits[slot] = (bits[slot] & ~clr) | on`
 *   (unless `test` already hits), and every node with a child pushes that child for later
 *   processing while its `next` sibling chain is consumed by the inner loop.
 * - Frame/stack: the target reserves 0x24 bytes (a 16-byte depth/pointer-count slot plus
 *   the DFS pointer stack) and keeps the logical depth counter at [esp+0x10]; the DFS
 *   stack is declared with 8 entries to reproduce that exact frame size.  Real nesting
 *   depth used by the algorithm is 4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 368/368 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Node Node;

struct Node {
    unsigned char pad0[4];
    Node *next;                              /* 0x04: sibling chain */
    unsigned char pad8[4];
    Node *child;                             /* 0x0c: first child */
    unsigned char pad10[0x46 - 0x10];
    unsigned char slot;                      /* 0x46: flag-slot id, 0 == none */
};

typedef struct Flags {
    unsigned char pad[0xee];
    short bits[256];                         /* 0xee: per-slot flag word */
} Flags;

void __fastcall t_4338e0(Flags *f, Node *n, int on, int clr, int test)
{
    Node *stack[8];
    int depth = 0;

    /* Root is updated only when it is a real, expandable node. */
    if (n->slot != 0 && n->child != 0) {
        if (on != 0) {
            if ((f->bits[n->slot] & test) == 0) {
                f->bits[n->slot] &= ~clr;
                f->bits[n->slot] |= on;
            }
        } else {
            f->bits[n->slot] &= ~clr;
            f->bits[n->slot] |= on;
        }
        n = n->next;
    }

    if (n == 0)
        return;

    do {
        if (depth != 0)
            n = stack[--depth];

        do {
            if (n->slot != 0) {
                if (on != 0) {
                    if ((f->bits[n->slot] & test) == 0) {
                        f->bits[n->slot] &= ~clr;
                        f->bits[n->slot] |= on;
                    }
                } else {
                    f->bits[n->slot] &= ~clr;
                    f->bits[n->slot] |= on;
                }
            }
            if (n->child != 0)
                stack[depth++] = n->child;
            n = n->next;
        } while (n != 0);
    } while (depth != 0);
}
