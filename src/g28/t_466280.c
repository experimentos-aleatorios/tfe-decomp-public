/*
 * probes/r_466280/cand.c -- Clean C reconstruction of 0x00466280
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466280 (TU 28), __fastcall cleanup/teardown routine.
 * - Semantics: Releases four object-array entries, walks an intrusive link list
 *   (releasing three members and freeing the node via 0x45ee00), then releases
 *   four single-object slots. Returns 0 for a null self, otherwise 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Vtbl {
    void (__stdcall *slot0)(void *);
    void (__stdcall *slot1)(void *);
    void (__stdcall *slot2)(void *);
} Vtbl;

typedef struct Obj {
    Vtbl *vt;
} Obj;

typedef struct Node {
    char pad0[4];
    Obj *obj04;
    Obj *obj08;
    Obj *obj0C;
    char pad10[4];
    struct Node *next;
} Node;

typedef struct Manager {
    char pad0[0x5E4];
    Obj *obj5e4;
    Obj *obj5e8;
    char pad5ec[4];
    Obj *obj5f0;
    Node *listHead;
    Obj *objArray[4];
    int objCount;
    char pad60c[0xD8];
    Obj *obj6e4;
} Manager;

extern void __fastcall fn_45ee00(Node *node);

int __fastcall t_466280(Manager *self)
{
    int i;
    Node *node;
    Obj *obj;
    Obj *o;

    if (self == 0)
        return 0;

    i = 0;
    if (self->objCount > 0) {
        Obj **p = self->objArray;
        do {
            obj = *p;
            if (obj != 0)
                obj->vt->slot2(obj);
            i++;
            p++;
        } while (i < self->objCount);
    }

    node = self->listHead;
    self->objCount = 0;
    while (node != 0) {
        Node *old;

        o = node->obj0C; o->vt->slot2(o);
        o = node->obj08; o->vt->slot2(o);
        o = node->obj04; o->vt->slot2(o);
        old = node;
        node = node->next;
        fn_45ee00(old);
    }

    self->listHead = 0;
    if (self->obj5f0 != 0) { obj = self->obj5f0; obj->vt->slot2(obj); }
    self->obj5f0 = 0;
    if (self->obj5e8 != 0) { obj = self->obj5e8; obj->vt->slot2(obj); }
    self->obj5e8 = 0;
    if (self->obj5e4 != 0) { obj = self->obj5e4; obj->vt->slot2(obj); }
    self->obj5e4 = 0;
    if (self->obj6e4 != 0) { obj = self->obj6e4; obj->vt->slot2(obj); }
    self->obj6e4 = 0;
    return 1;
}
