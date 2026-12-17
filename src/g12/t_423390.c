/* PORT NOTES:
 * probes/r_423390/cand.c -- Clean C reconstruction of 0x00423390 (158 B code / 160 B span)
 *
 * - Target: PC.EXE VA 0x00423390..0x0042342F (TU 12). Direct callers: 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Calling convention: __fastcall; `a` in ECX, `b` in EDX, `arg3`/`arg4` on stack.
 *
 * SEMANTICS:
 * - Initializes a spawn/output record `b` for entity slot `arg4` in context `a`.
 * - Stores g_00a319e8 into b->f10; returns early if it is 0.
 * - Calls fn_42e740(g_00a37c7c, 0x1667, 2, 0), then binds b->f08=a and b->f06=arg4.
 * - Looks up node a->items[arg4]; returns if NULL or node->field_3c is 0.
 * - Clears/initializes many fields, stores arg3 to b->f44, sets type 0x20,
 *   f3e=6, f04 = fn_418dd0() & 1, f36 = g_00a31b9c.
 */

typedef struct Node {
    unsigned char pad[0x3c];
    int field_3c;
} Node;

typedef struct A {
    unsigned char pad[0x30];
    Node *items[1];
} A;

typedef struct B {
    short f00;
    short pad02;
    short f04;
    short f06;
    void *f08;
    unsigned char pad0c[4];
    int f10;
    short f14;
    short f16;
    short f18;
    unsigned char pad1a[0x12];
    short f2c;
    short f2e;
    short f30;
    unsigned char pad32[4];
    short f36;
    short f38;
    short f3a;
    short f3c;
    short f3e;
    int f40;
    int f44;
} B;

extern int g_00a319e8;
extern short g_00a37c7c;
extern short g_00a31b9c;

extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern int __fastcall fn_418dd0(void);

void __fastcall t_423390(A *a, B *b, int arg3, int arg4)
{
    Node *n;
    int idx;

    b->f10 = g_00a319e8;
    if (g_00a319e8 == 0) {
        return;
    }

    fn_42e740((short)g_00a37c7c, 0x1667, 2, 0);

    b->f08 = a;

    idx = (short)arg4;
    b->f06 = (short)arg4;

    n = a->items[idx];
    if (n == 0) {
        return;
    }
    if (n->field_3c == 0) {
        return;
    }

    b->f3c = 0;
    b->f38 = 0;
    b->f3a = 0;
    b->f40 = 0;
    b->f00 = 0x20;
    b->f18 = 0;
    b->f16 = 0;
    b->f14 = 0;
    b->f44 = arg3;
    b->f2c = 0;
    b->f2e = 0;
    b->f30 = 0;

    b->f04 = (short)(fn_418dd0() & 1);
    b->f3e = 6;
    b->f36 = g_00a31b9c;
}
