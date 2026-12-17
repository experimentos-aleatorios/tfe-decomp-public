/*
 * probes/r_478020/cand.c -- readable reconstruction of PC.EXE 0x00478020
 *
 * PORT NOTES:
 *  - __fastcall: ecx = self, edx = unused, one stack argument (handle);
 *    returns int (texture handle, or -1 on failure).
 *  - Walks the singly linked list starting at self; a node matches when its
 *    field20 equals the requested handle.  When the list is exhausted (or a
 *    node matches) the texture slot is validated and its handle returned.
 *  - The texture cache tables are int rows of 7 entries (28-byte stride).
 *    Within a row: desc at index 10 (the descriptor table sits 0x28 bytes
 *    after the slot table), removed flag at index 9, handle at index 6.
 *  - fn_45b2b0 is a cdecl report helper called with (0, message).
 *  - Compiler: MSVC 5.0 SP3 (CL 11.00.7022), /nologo /Gr /O2 /c.
 */

typedef struct Node {
    int field00;
    struct Node *next;   /* +0x04 */
    int index;           /* +0x08 */
    int field0c;
    int field10;
    int field14;
    int field18;
    int field1c;         /* +0x1c */
    int field20;         /* +0x20 */
} Node;

extern int g_007af368[]; /* texture cache rows, 7 ints each */

extern char g_004b6cc4[]; /* "Cache error: cannot set a removed texture current" */
extern char g_004b6cf8[]; /* "Cache error: texture no used" */

extern int __cdecl fn_45b2b0();

int __fastcall t_478020(Node *self, int unused, int handle)
{
    Node *p;
    int idx;
    int *t;

    p = self;
    if (p->field1c != 0)
        return -1;

    while (p != 0) {
        if (p->field1c != 0)
            return -1;
        if (p->field20 == handle)
            goto found;
        p = p->next;
    }

    idx = self->index;
    t = g_007af368 + idx * 7;
    if (t[10] == 0)
        fn_45b2b0(0, (int)g_004b6cf8);
    if (t[9] != 0)
        fn_45b2b0(0, (int)g_004b6cc4);
    return t[6] != 0 ? t[6] : -1;

found:
    idx = p->index;
    t = g_007af368 + idx * 7;
    if (t[10] == 0)
        fn_45b2b0(0, (int)g_004b6cf8);
    if (t[9] != 0)
        fn_45b2b0(0, (int)g_004b6cc4);
    return t[6] != 0 ? t[6] : -1;
}
