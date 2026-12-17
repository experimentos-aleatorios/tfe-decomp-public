/*
 * probes/r_4720c0/READABLE.c -- Clean C reconstruction of 0x004720c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004720c0..0x004720f0 (38 B code / 48 B span, TU 30, GAME).
 * - Semantics: __fastcall method on `This4720c0*` (ECX). Loads the object
 *   pointer at this+0x578; if non-null, and obj->field0 != 0, and
 *   obj->child (+0x10) != 0, calls vtbl slot 2 (offset +8) as stdcall with
 *   the child pointer, then clears obj->child to NULL.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Vtbl4720c0 {
    void *slots[2];
    void (__stdcall *release)(void *self);
} Vtbl4720c0;

typedef struct Child4720c0 {
    Vtbl4720c0 *vtbl;
} Child4720c0;

typedef struct Obj4720c0 {
    int field0;
    unsigned char pad4[12];
    Child4720c0 *child;
} Obj4720c0;

typedef struct This4720c0 {
    unsigned char pad0[0x578];
    Obj4720c0 *obj;
} This4720c0;

void __fastcall t_4720c0(This4720c0 *self)
{
    Obj4720c0 *obj = self->obj;
    if (obj != 0 && obj->field0 != 0) {
        Child4720c0 *child = obj->child;
        if (child != 0) {
            child->vtbl->release(child);
            obj->child = 0;
        }
    }
}
