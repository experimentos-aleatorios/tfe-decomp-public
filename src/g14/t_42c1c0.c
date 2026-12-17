/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042c1c0..0x0042c22c (112 B span, 108 B code)
 * - Semantics: Traverses a linked Node structure using an explicit local
 *   pointer stack. For each visited node, pushes field_c if non-null,
 *   then walks next-chain calling fn_42c160(cur, child) and
 *   fn_42c160(cur, child->field_c/cur->field_c) while cur->field_c is set.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Node {
    char pad0[4];
    struct Node *next;    /* +0x04 */
    char pad8[4];
    struct Node *field_c; /* +0x0c */
} Node;

extern short __fastcall fn_42c160(Node *a, Node *b);

void __fastcall t_42c1c0(Node *node)
{
    Node *stack[8];
    int sp;
    Node *cur;
    Node *child;
    Node **slot;

    cur = node;
    if (cur == 0) {
        return;
    }

    sp = 0;
pop_check:
    if (sp != 0) {
        sp--;
        cur = stack[sp];
    }

    slot = &stack[sp];

loop:
    {
        Node *d = cur->field_c;
        if (d != 0) {
            *slot = d;
            sp++;
            slot++;
        }
    }

    child = cur->next;
    if (child != 0) {
        Node *d;
        if (fn_42c160(cur, child) == 0) {
            return;
        }
        d = child->field_c;
        if (d != 0) {
            do {
                if (fn_42c160(cur, d) == 0) {
                    return;
                }
                d = cur->field_c;
            } while (d != 0);
        }
    }

    cur = cur->next;
    if (cur != 0) {
        goto loop;
    }
    if (sp != 0) {
        goto pop_check;
    }
}
