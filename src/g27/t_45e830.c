/*
 * probes/r_45e830/READABLE.c -- Clean C reconstruction of 0x0045e830 (52 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045e830 (TU 27, GAME).
 * - Semantics: Early-out if self->field_8 == 1. If self->field_568 is NULL,
 *   tail-calls fn_462750(self). Otherwise loads sub = self->field_4 and calls
 *   fn_45e1f0(sub, self->field_0, 0, 0, sub->field_4, sub->field_8, 0, 0, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj45e830 {
    void *field_0;
    struct Obj45e830Sub *field_4;
    int field_8;
    char pad_c[0x568 - 0xc];
    void *field_568;
} Obj45e830;

typedef struct Obj45e830Sub {
    int field_0;
    int field_4;
    int field_8;
} Obj45e830Sub;

extern void __fastcall fn_45e1f0(Obj45e830Sub *self, void *a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
extern void __fastcall fn_462750(Obj45e830 *self);

void __fastcall t_45e830(Obj45e830 *self)
{
    Obj45e830Sub *sub;

    if (self->field_8 == 1)
        return;

    if (self->field_568 == 0) {
        fn_462750(self);
        return;
    }

    sub = self->field_4;
    fn_45e1f0(sub, self->field_0, 0, 0, sub->field_4, sub->field_8, 0, 0, 0);
}
