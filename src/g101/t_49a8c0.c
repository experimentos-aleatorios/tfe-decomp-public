/*
 * src/g00/t_49a8c0.c -- Clean C reconstruction of PC.EXE 0x0049a8c0
 *                    (186 B code / 192 B span; TU 101 of GAME).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049a8c0..0x0049a97a (6 B of 0x90 alignment padding
 *   follow the code, so the function occupies a 192 B span).
 * - Semantics: the owner allocates a 0x24-byte node through its allocator vtable
 *   (slot 0, invoked as alloc(owner, 1, 0x24)), caches the node at owner+0x144
 *   and installs the three node interface pointers (g_0049aed0, g_0049b350,
 *   g_0049b380) plus a zeroed counter at node+0x10.
 *   After fn_49a980(owner) the node state is derived from the owner flags:
 *     owner+0x04 != 0 -> fn_49ab40(owner); if owner+0xdc is set, owner+0xb0 = 1
 *     owner+0x04 == 0 -> owner+0xdc = 0 and owner+0xa0 = 1
 *   node+0x14 (state) = selector ? (owner+0xb0 ? 1 : 2) : 0
 *   node+0x18 = 0, node+0x20 = 0
 *   node+0x1c (count) = owner+0xb0 ? owner+0xa0 * 2 : owner+0xa0
 * - Inputs: ECX = owner object (GameObj *), EDX = state selector (int).
 * - Output: none (void); the initialized node stays reachable via owner+0x144.
 * - Data: node interface tables g_0049aed0 / g_0049b350 / g_0049b380.
 * - Calls: fn_49a980(owner) and, conditionally, fn_49ab40(owner).
 * - Compiler: MSVC 5.0 SP3 CL.EXE 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 192/192 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct NodeIfaceA NodeIfaceA;
typedef struct NodeIfaceB NodeIfaceB;
typedef struct NodeIfaceC NodeIfaceC;
typedef struct GameObj GameObj;

struct NodeIfaceA { char opaque[4]; };
struct NodeIfaceB { char opaque[4]; };
struct NodeIfaceC { char opaque[4]; };

typedef struct Node {
    NodeIfaceA *ifaceA;
    NodeIfaceB *ifaceB;
    NodeIfaceC *ifaceC;
    int pad0c;
    int field10;
    int state14;
    int field18;
    int count1c;
    int field20;
} Node; /* sizeof == 0x24 */

typedef struct AllocVtbl {
    void *(__fastcall *alloc)(GameObj *self, int mode, int size);
} AllocVtbl;

struct GameObj {
    void *unused00;
    AllocVtbl *vtbl;
    char pad08[0x98];
    int countA0;
    int flagA4;
    char padA8[8];
    int flagB0;
    char padB4[0x28];
    int flagDC;
    char padE0[0x64];
    Node *node144;
};

extern NodeIfaceA g_0049aed0;
extern NodeIfaceB g_0049b350;
extern NodeIfaceC g_0049b380;
extern void __fastcall fn_49a980(GameObj *obj);
extern void __fastcall fn_49ab40(GameObj *obj);

void __fastcall t_49a8c0(GameObj *obj, int selector)
{
    Node *node;
    int one;

    node = (Node *)obj->vtbl->alloc(obj, 1, sizeof(Node));
    obj->node144 = node;
    node->ifaceA = &g_0049aed0;
    node->ifaceB = &g_0049b350;
    node->ifaceC = &g_0049b380;
    node->field10 = 0;

    fn_49a980(obj);

    if (obj->flagA4 != 0) {
        fn_49ab40(obj);
        one = 1;
    } else {
        one = 1;
        obj->flagDC = 0;
        obj->countA0 = one;
    }
    if (obj->flagDC != 0)
        obj->flagB0 = one;

    if (selector != 0) {
        if (obj->flagB0 != 0)
            node->state14 = one;
        else
            node->state14 = 2;
    } else {
        node->state14 = 0;
    }

    node->field20 = 0;
    node->field18 = 0;

    if (obj->flagB0 != 0)
        node->count1c = obj->countA0 * 2;
    else
        node->count1c = obj->countA0;
}
