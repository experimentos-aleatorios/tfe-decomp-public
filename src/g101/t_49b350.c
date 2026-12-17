/*
 * probes/r_49b350/READABLE.c -- Clean C reconstruction of 0x0049b350 (38 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049b350..0x0049b376 (TU 101, leaf, 0 direct callers).
 * - Semantics: __fastcall method on ECX=this. Reads object pointer at
 *   this+0x144 and clears its +0x0C field to 0. Then dispatches two virtual
 *   calls through the vtable pointer at this+0x154: slot +0x08 and slot +0x0C,
 *   both invoked with ECX=this.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 38 B code, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj144 {
    char pad0[0x0C];
    int field_0C;
} Obj144;

typedef struct Vtbl154 {
    void (__fastcall *slot0)(void *self);
    void (__fastcall *slot4)(void *self);
    void (__fastcall *slot8)(void *self);
    void (__fastcall *slotC)(void *self);
} Vtbl154;

typedef struct This49b350 {
    char pad0[0x144];
    Obj144 *obj144;
    char pad148[0x0C];
    Vtbl154 *vtbl154;
} This49b350;

void __fastcall t_49b350(This49b350 *self)
{
    self->obj144->field_0C = 0;
    self->vtbl154->slot8(self);
    self->vtbl154->slotC(self);
}
