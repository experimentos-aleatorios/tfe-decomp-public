/*
 * probes/r_44e840/cand.c -- Clean C reconstruction of 0x0044e840
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e840..0x0044e920 (211 B code, 224 B span)
 * - Semantics: Iterative scene-graph traversal. Walks a node linked list;
 *   when node->child is set, pushes (cur, child) on a local stack. Computes
 *   a local transform via fn_459280, then if the node needs propagation
 *   (child, next, or field_38->flags & 2), composes cur*tmp18 into
 *   node->matrix via fn_44e690/fn_458810 and descends into it. At leaf,
 *   pops stack until empty.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 */

typedef struct Node {
    int field_00;                   /* +0x00 */
    struct Node *next;              /* +0x04 */
    int field_08;                   /* +0x08 */
    struct Node *child;             /* +0x0c */
    char field_10[8];               /* +0x10 */
    char matrix[20];                /* +0x18 */
    char field_2c[12];              /* +0x2c */
    struct NodeFlag *field_38;      /* +0x38 */
} Node;

typedef struct NodeFlag {
    char pad0[5];
    unsigned char flags;            /* +0x05 */
} NodeFlag;

typedef struct StackEntry {
    void *transform;                /* +0x00 */
    void *pad;                      /* +0x04 */
    Node *child;                    /* +0x08 */
} StackEntry;

extern void __fastcall fn_4585e0(void *p);
extern void __fastcall fn_458630(void *p);
extern void __fastcall fn_44e690(Node *node, void *out);
extern void __fastcall fn_458810(void *dst, void *a, void *b);
extern void __fastcall fn_459280(void *a, void *b, void *out);

void __fastcall t_44e840(Node *node, void *transform)
{
    StackEntry stack[10];           /* esp+0x38, 0x78 bytes */
    char tmp18[32];                 /* esp+0x18 */
    char tmp14[4];                  /* esp+0x14 */
    int count;                      /* esp+0x10 */
    void *cur;

    cur = transform;
    count = 0;
    fn_4585e0(cur);
    fn_458630(cur);

loop_pop:
    if (count != 0) {
        count--;
        cur = stack[count].transform;
        fn_4585e0(cur);
        fn_458630(cur);
        node = stack[count].child;
    }

loop_node:
    if (node->child != 0) {
        stack[count].child = node->child;
        stack[count].transform = cur;
        count++;
    }

    fn_459280(node->field_10, node->field_2c, tmp14);

    if (node->child != 0 || node->next != 0 ||
        (node->field_38->flags & 2) != 0) {
        fn_44e690(node, tmp18);
        fn_458810(cur, tmp18, node->matrix);
        cur = node->matrix;
        fn_4585e0(cur);
        fn_458630(cur);
    }

    node = node->next;
    if (node != 0) {
        goto loop_node;
    }
    if (count != 0) {
        goto loop_pop;
    }
}
