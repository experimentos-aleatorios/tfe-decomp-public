/*
 * probes/r_493a90/READABLE.c -- Clean C reconstruction of 0x00493a90 (49 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493a90..0x00493ac1 (TU 100, GAME).
 * - Semantics: __fastcall member-like method on `self` (ECX). Calls fn_493a40(self, 0xD8),
 *   then conditionally calls fn_493ad0(self) if self->field_c8 != 0 and
 *   fn_493b80(self) if self->field_d4 != 0.
 * - Layout: fields at +0xC8 and +0xD4 are 32-bit values; struct padding used to
 *   reach those offsets.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (built=64 target_code=49 target_span=64 differing=0),
 *   lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Obj493a90 {
    char pad0[0xC8];
    int field_c8;
    char padCC[0xD4 - 0xCC];
    int field_d4;
} Obj493a90;

extern void __fastcall fn_493a40(Obj493a90 *self, int param);
extern void __fastcall fn_493ad0(Obj493a90 *self);
extern void __fastcall fn_493b80(Obj493a90 *self);

void __fastcall t_493a90(Obj493a90 *self)
{
    fn_493a40(self, 0xD8);
    if (self->field_c8 != 0) {
        fn_493ad0(self);
    }
    if (self->field_d4 != 0) {
        fn_493b80(self);
    }
}
