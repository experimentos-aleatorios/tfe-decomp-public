/*
 * src/g14/t_42d260.c -- Clean C reconstruction of 0x0042d260 (200 B code / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d260..0x0042d330 (TU 14, GAME).
 * - Semantics: Iterative stack-based DFS traversal relocating pointer fields
 *   (f00, f04, f08, f0c, f38, f3c) across a linked scene/hierarchy Node graph
 *   via fn_42d150 / fn_42d1e0, setting visited bit 0x02 on flags47 and pushing
 *   f0c sibling branches onto a 49-entry stack while walking f04 chains.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Node {
    struct Node *f00;
    struct Node *f04;
    struct Node *f08;
    struct Node *f0c;
    unsigned char pad10[0x28];
    struct Node *f38;
    struct Node *f3c;
    unsigned char pad40[7];
    unsigned char flags47;
} Node;

extern void __fastcall fn_42d150(void *p);
extern void __fastcall fn_42d1e0(void *p);

void __fastcall t_42d260(void *root)
{
    Node **top;
    Node *stack[49];
    int sp = 0;
    Node *n;
    Node **p04;
    Node **p0c;

    fn_42d150(root);
    n = *(Node **)root;
    if (n->flags47 & 2) {
        return;
    }

    do {
        if (sp != 0) {
            n = stack[sp - 1];
            --sp;
        }
        top = &stack[sp];

        do {
            if (n->f00 != 0) {
                fn_42d150(&n->f00);
            }
            p04 = &n->f04;
            if (*p04 != 0) {
                fn_42d150(p04);
            }
            p0c = &n->f0c;
            if (*p0c != 0) {
                fn_42d150(p0c);
            }
            if (n->f08 != 0) {
                fn_42d150(&n->f08);
            }
            if (n->f38 != 0) {
                fn_42d1e0(&n->f38);
            }
            if (n->f3c != 0) {
                fn_42d150(&n->f3c);
            }

            {
                unsigned char fl = n->flags47;
                fl |= 2;
                n->flags47 = fl;
                if (n->f0c != 0) {
                    ++sp;
                    *top++ = n->f0c;
                }
            }

            n = *p04;
        } while (n != 0);
    } while (sp != 0);
}
