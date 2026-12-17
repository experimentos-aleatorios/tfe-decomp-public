/*
 * src/g00/t_409030.c -- Clean C reconstruction of 0x00409030 (26 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409030..0x00409050 (TU 0, GAME, leaf helper).
 * - Semantics: Walks a singly-linked list rooted at g_00a6928c, returning the
 *   first node whose key field (+0x04) equals the __fastcall ecx argument.
 *   Returns 0 (NULL) if the list ends without a match. Node layout: int key at
 *   +0x04, next pointer at +0x18.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Node {
    unsigned char pad0[4];
    int key;
    unsigned char pad1[0x10];
    struct Node *next;
} Node;

extern Node *g_00a6928c;

Node * __fastcall t_409030(int key)
{
    Node *p = g_00a6928c;
    for (;;) {
        if (p->key == key)
            return p;
        p = p->next;
        if (p == 0)
            return 0;
    }
}
