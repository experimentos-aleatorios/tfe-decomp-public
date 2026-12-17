/*
 * probes/r_414b50/READABLE.c -- Clean C reconstruction of 0x00414b50 (29 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414b50..0x00414b70 (TU 11, region GAME).
 * - Semantics: Swaps two fields (flag at +0x30 and next at +0x04) between two node-like
 *   structures pointed to by ecx/edx (fastcall). Leaf function, no globals/callees.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct Node {
    unsigned char pad0[4];   /* 0x00..0x03 */
    int next;                /* 0x04 */
    unsigned char pad1[0x28];/* 0x08..0x2f */
    unsigned char flag;      /* 0x30 */
} Node;

void __fastcall t_414b50(Node *a, Node *b)
{
    unsigned char ta;
    unsigned char tb;
    int pa;
    int pb;

    ta = a->flag;
    tb = b->flag;
    a->flag = tb;
    pb = b->next;
    b->flag = ta;
    pa = a->next;
    a->next = pb;
    b->next = pa;
}
