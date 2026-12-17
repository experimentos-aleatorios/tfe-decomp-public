/*
 * probes/r_493ff0/READABLE.c -- Clean C reconstruction of 0x00493ff0 (40 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493ff0..0x00494018 (TU 100, GAME).
 * - Semantics: __fastcall method on object in ECX. Calls fn_493a40(this, 0xdd),
 *   then fn_493a60(this, 4), then fn_493a60(this, this->field_c0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 40/40 B code, 48 B span, 0 differing, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj493ff0 {
    unsigned char pad0[0xc0];
    int field_c0;
} Obj493ff0;

extern void __fastcall fn_493a40(Obj493ff0 *self, int arg);
extern void __fastcall fn_493a60(Obj493ff0 *self, int arg);

void __fastcall t_493ff0(Obj493ff0 *self)
{
    fn_493a40(self, 0xdd);
    fn_493a60(self, 4);
    fn_493a60(self, self->field_c0);
}
