/*
 * probes/r_408fa0/cand.c -- Clean C reconstruction of 0x00408fa0 (132 B code / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00408fa0..0x00409024 (TU 0).
 * - Semantics: Unlink a node looked up by key from a doubly-linked list,
 *   merge size fields into predecessor, update global counters, zero node.
 *   Returns 1 on success, 0 if key is null or not found.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>
#pragma intrinsic(memset)

typedef struct Node {
    int field_0;
    unsigned char pad4[0x08 - 0x04];
    int field_8;
    int field_c;
    int field_10;
    struct Node *prev;  /* +0x14 */
    struct Node *next;  /* +0x18 */
} Node;

extern Node * __fastcall fn_409030(int key);
extern int g_004c63b4;
extern int g_004c63b8;
extern int g_004c63bc;

int __fastcall t_408fa0(int key)
{
    Node *node;
    Node *prev;
    Node *next;

    if (key && (node = fn_409030(key)) != 0) {
        prev = node->prev;
        next = node->next;
        prev->next = next;
        if (next) {
            Node *n2 = node->next;
            n2->prev = prev;
        }

        if (prev->field_c == 0) {
            prev->field_c = (int)node;
            prev->field_10 = node->field_10 + node->field_0;
        } else {
            prev->field_10 += node->field_10 + node->field_0;
        }

        g_004c63b4--;
        g_004c63b8 -= node->field_8;
        g_004c63bc += node->field_8;

        memset(node, 0, 0x1c);
        return 1;
    }
    return 0;
}
