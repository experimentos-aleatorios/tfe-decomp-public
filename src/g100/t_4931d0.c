/*
 * probes/r_4931d0/READABLE.c -- Clean C reconstruction of 0x004931d0 (105 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004931d0..0x00493239 (TU 100, GAME).
 * - Semantics: Unless `param` is 1, retag the node's tag (mode 12, save param)
 *   and invoke its method; then allocate a 128-byte item with fn_492e10, fill
 *   its fields from the four stack arguments, and push it onto the manager's
 *   list at offset 0x44.
 * - Inputs: node (ecx), param (edx), four trailing stack arguments.
 * - Globals/structs: no globals; Node { tag, manager }, Tag { method, mode,
 *   param }, Manager { last }, Item with 0x30-byte fields.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT: PASS (built=112, target_code=105,
 *   differing=0), lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Node Node;
typedef struct Item Item;

typedef void (__fastcall *TagMethod)(Node *node);

typedef struct Tag {
    TagMethod method;           /* 0x00 */
    unsigned char pad0[0x10];   /* 0x04..0x13 */
    int mode;                   /* 0x14 */
    int param;                  /* 0x18 */
} Tag;

typedef struct Manager {
    unsigned char pad0[0x44];   /* 0x00..0x43 */
    Item *last;                 /* 0x44 */
} Manager;

typedef struct Node {
    Tag *tag;                   /* 0x00 */
    Manager *manager;           /* 0x04 */
} Node;

struct Item {
    int field0;                 /* 0x00 */
    int field4;                 /* 0x04 */
    int field8;                 /* 0x08 */
    int fieldC;                 /* 0x0c */
    unsigned char pad10[0x10];  /* 0x10..0x1f */
    int field20;                /* 0x20 */
    unsigned char pad24[4];     /* 0x24..0x27 */
    int field28;                /* 0x28 */
    Item *link;                 /* 0x2c */
};

extern Item * __fastcall fn_492e10(Node *node, int param, int size);

void __fastcall t_4931d0(Node *node, int param, int a1, int a2, int a3, int a4)
{
    Manager *manager = node->manager;
    Item *item;

    if (param != 1) {
        node->tag->mode = 12;
        node->tag->param = param;
        node->tag->method(node);
    }

    item = fn_492e10(node, param, 128);
    item->field0 = 0;
    item->field28 = 0;
    item->field4 = a3;
    item->field8 = a2;
    item->fieldC = a4;
    item->field20 = a1;
    item->link = manager->last;
    manager->last = item;
}
