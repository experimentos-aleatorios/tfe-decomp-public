/*
 * src/g00/t_409050.c -- Clean C reconstruction of 0x00409050 (20 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409050..0x00409070 (TU 0, GAME).
 * - Semantics: Returns n->f8 (field at +0x08) of the node found by fn_409030(key),
 *   or 0 if key is 0 or the lookup fails. Fastcall: key in ecx, result in eax.
 * - Callee: fn_409030 (0x00409030) linked-list lookup by key.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Node {
    int f0;
    int f4;
    int f8;
    struct Node *fc;
    int acc;
    struct Node *prev;
    struct Node *next;
} Node;

extern Node * __fastcall fn_409030(int key);

int __fastcall t_409050(int key)
{
    Node *n;
    if (key) {
        n = fn_409030(key);
        if (n) {
            return n->f8;
        }
    }
    return 0;
}
