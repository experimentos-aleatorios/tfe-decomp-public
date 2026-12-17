/*
 * probes/r_493160/cand.c -- Clean C reconstruction of 0x00493160
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493160..0x004931d0 (105 B code / 112 B span).
 * - Semantics: If param != 1, notifies current object via virtual call with
 *   type 0xC and param; allocates/inits a 0x80-byte entry via fn_492e10,
 *   fills fields from stack args, and links it into this->field_04->field_40.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct This This;
typedef struct Node Node;

typedef void (__fastcall *ObjMethod)(This *self);

typedef struct ObjA {
    ObjMethod vfunc;            /* 0x00 */
    char pad4[0x10];            /* 0x04..0x13 */
    int field_14;               /* 0x14 */
    int field_18;               /* 0x18 */
} ObjA;

typedef struct ObjB {
    char pad0[0x40];            /* 0x00..0x3f */
    Node *field_40;             /* 0x40 */
} ObjB;

struct This {
    ObjA *obj;                  /* 0x00 */
    ObjB *field_04;             /* 0x04 */
};

struct Node {
    int field_00;               /* 0x00 */
    int field_04;               /* 0x04 */
    int field_08;               /* 0x08 */
    int field_0c;               /* 0x0c */
    char pad10[0x10];           /* 0x10..0x1f */
    int field_20;               /* 0x20 */
    char pad24[4];              /* 0x24..0x27 */
    int field_28;               /* 0x28 */
    Node *field_2c;             /* 0x2c */
};

extern Node *__fastcall fn_492e10(This *self, int param, int size);

void __fastcall t_493160(This *self, int param, int a1, int a2, int a3, int a4)
{
    ObjB *b = self->field_04;
    Node *n;

    if (param != 1) {
        self->obj->field_14 = 0xC;
        self->obj->field_18 = param;
        self->obj->vfunc(self);
    }

    n = fn_492e10(self, param, 0x80);
    n->field_00 = 0;
    n->field_28 = 0;
    n->field_04 = a3;
    n->field_08 = a2;
    n->field_0c = a4;
    n->field_20 = a1;
    n->field_2c = b->field_40;
    b->field_40 = n;
}
