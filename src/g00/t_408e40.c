/*
 * probes/r_408e40/cand.c -- Clean C reconstruction of 0x00408e40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00408e40..0x00408ec5 (133 B)
 * - Semantics: Reset/init globals and a linked-list node at g_00a6928c.
 *   Clears g_004c63b4; if g_004c63c0 non-null, calls fn_45ee00(g_004c63c0).
 *   Allocates via fn_45ec00(0x4c4b40), stores into g_004c63c0, aligns up by 3
 *   to 4-byte boundary into g_00a6928c, initializes node header fields to 0,
 *   sets node+0x0c to &node+0x1c, node+0x10 to 0x4c4b24, g_004c63b8=0,
 *   g_004c63bc=0x4c4b40.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Node {
    struct Node *field_00;
    struct Node *field_04;
    struct Node *field_08;
    struct Node **field_0c;
    void *field_10;
    struct Node *field_14;
    struct Node *next;          /* 0x18 */
    struct Node *field_1c;
} Node;

extern Node *g_00a6928c;
extern int g_004c63b4;
extern int g_004c63b8;
extern void *g_004c63bc;
extern void *g_004c63c0;

extern void __fastcall fn_45ee00(void *self);
extern void *__fastcall fn_45ec00(void *a1);

void __fastcall t_408e40(void *self)
{
    Node *n;
    int zero;
    void **p;

    p = &self;
    (void)p;
    zero = 0;
    g_004c63b4 = zero;
    if (g_004c63c0 != 0) {
        fn_45ee00(g_004c63c0);
    }

    g_004c63c0 = fn_45ec00((void *)0x4c4b40);
    n = (Node *)(((unsigned int)g_004c63c0 + 3) & ~3u);
    g_00a6928c = n;

    n->next = (Node *)zero;
    g_00a6928c->field_14 = (Node *)zero;
    g_00a6928c->field_04 = (Node *)zero;
    g_00a6928c->field_08 = (Node *)zero;
    g_00a6928c->field_00 = (Node *)zero;
    g_00a6928c->field_0c = &g_00a6928c->field_1c;
    g_00a6928c->field_10 = (void *)0x4c4b24;
    g_004c63b8 = zero;
    g_004c63bc = (void *)0x4c4b40;
}
