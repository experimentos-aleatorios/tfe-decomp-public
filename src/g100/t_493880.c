/*
 * probes/r_493880/READABLE.c -- Clean C reconstruction of 0x00493880
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493880..0x004938b2 (50 B code / 64 B span)
 * - Semantics: cleanup/destructor-like method on an object; iterates indices 1
 *   down to 0 calling fn_493790(self, i), then calls fn_496860(self,
 *   self->field_4, 0x50), clears field_4, and calls fn_458300(self).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj493880 {
    char pad0[4];
    int field_4;
} Obj493880;

extern void __fastcall fn_493790(Obj493880 *self, int idx);
extern void __fastcall fn_496860(Obj493880 *self, int arg, int flags);
extern void __fastcall fn_458300(Obj493880 *self);

void __fastcall t_493880(Obj493880 *self)
{
    int i;

    for (i = 1; i >= 0; i--) {
        fn_493790(self, i);
    }

    fn_496860(self, self->field_4, 0x50);
    self->field_4 = 0;
    fn_458300(self);
}
