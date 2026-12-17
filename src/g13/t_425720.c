/*
 * probes/r_425720/cand.c -- Clean C reconstruction of 0x00425720
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00425720..0x00425830 (270 B code / 272 B span, TU 13, GAME)
 * - Semantics: Transforms an object's local sub-objects into world/display space
 *   and submits them for rendering. First processes the primary child node from
 *   self->field_10->next, then processes one sibling node (node->next) applying
 *   per-node rotation offsets from node+0x40/42/44 (>>4).
 * - Globals: g_00a5c680 is a transform/display context object.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct ChildNode {
    char pad0[4];
    struct ChildNode *next; /* +0x04 */
    char pad8[8];
    char field_10[0x30];    /* +0x10 */
    short field_40;         /* +0x40 */
    short field_42;         /* +0x42 */
    short field_44;         /* +0x44 */
} ChildNode;

typedef struct Node10 {
    char pad0[4];
    ChildNode *next;        /* +0x04 */
} Node10;

typedef struct Obj {
    char pad0[0x10];
    Node10 *field_10;       /* +0x10 */
    char field_14[8];       /* +0x14 */
    char field_1c[8];       /* +0x1c */
} Obj;

extern char g_00a5c680[];

extern void __fastcall fn_4585e0(void *ctx);
extern void __fastcall fn_458630(void *ctx);
extern void __fastcall fn_458650(void *ctx, void *arg);
extern void __fastcall fn_459280(void *ctx, void *out, void *arg2);
extern void __fastcall fn_458810(void *ctx, void *arg, void *out);
extern void __fastcall fn_4250b0(Obj *self, ChildNode *node, int a2, int a3, int a4);

void __fastcall t_425720(Obj *self, int a2, int a3, int a4)
{
    struct {
        char buf10[0xc];
        char buf1c[0x14];
        char buf30[0xc];
        char buf3c[0x20];
        char buf5c[0x14];
        char buf70[0xc];
    } s;
    ChildNode *node;

    node = self->field_10->next;

    fn_4585e0(g_00a5c680);
    fn_458630(g_00a5c680);

    fn_459280((void *)self->field_14, s.buf30, s.buf10);
    fn_458650((void *)self->field_1c, s.buf3c);

    fn_458810(g_00a5c680, s.buf3c, s.buf1c);

    fn_4585e0(s.buf1c);
    fn_458630(s.buf1c);

    fn_4250b0(self, node, a2, a3, a4);

    node = node->next;
    if (node != 0) {
        fn_459280((void *)node->field_10, s.buf70, s.buf10);
        ((short *)s.buf10)[2] = (short)(node->field_40 >> 4);
        ((short *)s.buf10)[3] = (short)(node->field_42 >> 4);
        ((short *)s.buf10)[4] = (short)(node->field_44 >> 4);
        fn_458650((void *)((char *)s.buf10 + 4), s.buf3c);
        fn_458810(s.buf1c, s.buf3c, s.buf5c);
        fn_4585e0(s.buf5c);
        fn_458630(s.buf5c);
        fn_4250b0(self, node, a2, a3, a4);
    }
}
