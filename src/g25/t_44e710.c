/*
 * probes/r_44e710/READABLE.c -- clean C reconstruction of 0x0044e710 (290 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e710..0x0044e832 (TU 25, GAME). __fastcall: arg1 = object
 *   handle in ECX, arg2 = render context in EDX.
 * - Semantics: depth-first traversal of a display-list tree rooted at arg1->node.
 *     * The walk uses an explicit stack of 3-dword frames {ctx, pad, node} (0xcc bytes
 *       of frame space => up to 16 entries of 12 B above the 0x1c scratch area).
 *     * Each visited node's "current context" (bp) is torn down and rebuilt around the
 *       node visit: fn_4585e0(ctx) then fn_458630(ctx) (context reset / apply pairs).
 *     * A child node is pushed onto the stack and descended into immediately.
 *     * A node is drawn when it has a child, has a sibling, or its flag word's bit 1
 *       (0x2 at node->flags+5) is set. Drawing does:
 *         - fn_459280(&node->field_10, &node->field_2c, &out)  (build local scratch)
 *         - copy 9 shorts from the shared stream `data` into node->matrix
 *         - fn_458810(ctx, data, node->matrix)  (emit geometry; `data` advances by 32 B)
 *         - the freshly filled node->matrix becomes the new context, torn down/rebuilt.
 *     * When a node has no sibling, the stack is popped (frame ctx/node restored) until
 *       either a sibling is found or the stack is empty.
 * - Note: fn_458810 must observe the *pre-increment* stream pointer, hence the explicit
 *   `src` snapshot before `data += 16`.
 * - Callees: fn_4585e0 (0x4585e0), fn_458630 (0x458630, verified), fn_459280 (0x459280),
 *   fn_458810 (0x458810). No globals, no imports, no strings.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 304/304 B span, target code 290 B, 0 differing bytes, 8 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct NodeFlags {
    char pad0[5];
    unsigned char bits;             /* +0x05: bit 0x02 = force draw */
} NodeFlags;

typedef struct Node {
    int field_00;                   /* +0x00 */
    struct Node *next;              /* +0x04: sibling */
    int field_08;                   /* +0x08 */
    struct Node *child;             /* +0x0c */
    char field_10[8];               /* +0x10 */
    short matrix[9];                /* +0x18: transform matrix / draw context */
    char pad_2a[2];
    char field_2c[12];              /* +0x2c */
    NodeFlags *flags;               /* +0x38 */
} Node;

typedef struct Ctx {
    int field_00;                   /* +0x00 */
    Node *node;                     /* +0x04: root of the list */
    short *data;                    /* +0x08: vertex stream cursor */
} Ctx;

typedef struct Frame {
    void *ctx;                      /* +0x00 */
    int pad;                        /* +0x04 */
    Node *node;                     /* +0x08 */
} Frame;

extern void __fastcall fn_4585e0(void *ctx);
extern void __fastcall fn_458630(void *ctx);
extern void __fastcall fn_459280(void *a, void *b, void *out);
extern void __fastcall fn_458810(void *ctx, short *src, short *dst);

void __fastcall t_44e710(Ctx *c, void *ctxArg)
{
    Node *node;
    short *data;
    Frame stack[16];
    Frame *sp;
    int count;
    void *ctx;
    int out;

    node = c->node;
    data = c->data;
    count = 0;
    ctx = ctxArg;

    fn_4585e0(ctx);
    fn_458630(ctx);

    for (;;) {
        /* Pop a saved frame (if any) and rebuild its context. */
        if (count != 0) {
            count--;
            ctx = stack[count].ctx;
            fn_4585e0(ctx);
            fn_458630(ctx);
            node = stack[count].node;
        }
        sp = &stack[count];

        /* Walk the sibling chain at this level. */
        for (;;) {
            if (node->child != 0) {
                sp->node = node->child;
                sp->ctx = ctx;
                count++;
                sp++;
            }

            if (node->child != 0 || node->next != 0 || (node->flags->bits & 0x02) != 0) {
                fn_459280(node->field_10, node->field_2c, &out);
                node->matrix[0] = data[0];
                node->matrix[1] = data[1];
                node->matrix[2] = data[2];
                node->matrix[3] = data[3];
                node->matrix[4] = data[4];
                node->matrix[5] = data[5];
                node->matrix[6] = data[6];
                node->matrix[7] = data[7];
                node->matrix[8] = data[8];
                {
                    short *src = data;
                    data += 16;
                    fn_458810(ctx, src, node->matrix);
                }
                ctx = node->matrix;
                fn_4585e0(ctx);
                fn_458630(ctx);
            }

            node = node->next;
            if (node == 0)
                break;
        }

        if (count == 0)
            break;
    }
}
