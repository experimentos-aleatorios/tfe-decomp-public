/*
 * src/g00/t_410f90.c -- Clean C reconstruction of 0x00410f90 (88 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00410f90..0x00410ff0 (TU 0, GAME).
 * - Semantics: DFS-like traversal over a node tree rooted at
 *   self->root->head (+0x20->+0x04), using a 16-entry local stack.
 *   For each visited node: if node->field_46 != 0, stores node into
 *   self->slots[(u8)field_46] (+0x2C indexed array); if node->child
 *   (+0x0C) != 0, pushes child onto stack. Returns 1 if root head is
 *   non-null, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Node {
    unsigned char pad0[4];
    struct Node *next;      /* +0x04 */
    unsigned char pad8[4];
    struct Node *child;     /* +0x0C */
    unsigned char pad10[0x36];
    unsigned char field_46; /* +0x46 */
} Node;

typedef struct Root {
    unsigned char pad0[4];
    Node *head;             /* +0x04 */
} Root;

typedef struct Obj {
    unsigned char pad0[0x20];
    Root *root;             /* +0x20 */
    unsigned char pad24[8];
    Node *slots[1];         /* +0x2C */
} Obj;

int __fastcall t_410f90(Obj *self)
{
    Node *stack[16];
    int sp;
    Node *node;

    node = self->root->head;
    sp = 0;
    if (node != 0) {
        do {
            Node **slot_ptr;
            if (sp != 0) {
                sp--;
                node = stack[sp];
            }
            slot_ptr = &stack[sp];
            do {
                if (node->field_46 != 0) {
                    self->slots[(unsigned int)(unsigned char)node->field_46] = node;
                }
                if (node->child != 0) {
                    *slot_ptr = node->child;
                    sp++;
                    slot_ptr++;
                }
                node = node->next;
            } while (node != 0);
        } while (sp != 0);
        return 1;
    }
    return 0;
}
