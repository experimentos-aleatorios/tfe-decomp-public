/*
 * probes/r_496ad0/READABLE.c -- Clean C reconstruction of 0x00496ad0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496ad0 (TU 101, GAME region), 69 B code / 80 B span.
 * - Semantics: If self->field_a8 is nonzero, returns early. Otherwise clears
 *   field_8/field_c/field_10 on the object at self->field_148 and stores arg
 *   into field_14. If arg is nonzero, sets vtable field +0x14 to 4 and calls
 *   vtable[0] on self; if zero, installs callback fn_496b20 at obj->field_4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Obj148 {
    char pad0[4];
    void (*field_4)(void);
    int field_8;
    int field_c;
    int field_10;
    int field_14;
} Obj148;

typedef struct Vtbl {
    void (__fastcall *func0)(void *self);
    char pad4[0x10];
    int field_14;
} Vtbl;

typedef struct This {
    Vtbl *vtbl;
    char pad4[0xa4];
    int field_a8;
    char pad_ac[0x9c];
    Obj148 *field_148;
} This;

extern void fn_496b20(void);

void __fastcall t_496ad0(This *self, int arg)
{
    Obj148 *obj = self->field_148;
    if (self->field_a8 != 0)
        return;
    obj->field_8 = 0;
    obj->field_c = 0;
    obj->field_10 = 0;
    obj->field_14 = arg;
    if (arg) {
        self->vtbl->field_14 = 4;
        self->vtbl->func0(self);
    } else {
        obj->field_4 = fn_496b20;
    }
}
