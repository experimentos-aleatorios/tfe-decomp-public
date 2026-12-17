/*
 * probes/r_4938f0/READABLE.c -- Clean C reconstruction of 0x004938f0 (29 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004938f0..0x0049390f (TU 100, GAME).
 * - Semantics: __fastcall method on ECX object (this in esi). If the vtable/object
 *   pointer at +0x04 is non-null, calls virtual slot +0x28 (11th 4-byte slot).
 *   Then clears fields +0x04 and +0x10 to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (built=32, target_code=29, target_span=32, differing=0),
 *   lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Obj4938f0 {
    char pad0[4];
    struct Obj4938f0Vtbl *vt;
    char pad8[8];
    int field10;
} Obj4938f0;

typedef struct Obj4938f0Vtbl {
    void (__fastcall *slots[11])(Obj4938f0 *self);
} Obj4938f0Vtbl;

void __fastcall t_4938f0(Obj4938f0 *self)
{
    if (self->vt != 0) {
        self->vt->slots[10](self);
    }
    self->vt = 0;
    self->field10 = 0;
}
