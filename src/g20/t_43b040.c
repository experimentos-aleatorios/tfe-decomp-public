/*
 * probes/r_43b040/READABLE.c -- Clean C reconstruction of 0x0043b040
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0043b040..0x0043b077 (55 B code / 64 B span, TU 20).
 * - Semantics: __fastcall method on an object; if the pointers at offsets
 *   +0x2184 and +0x2188 are non-null, releases each via fn_42ddb0 (0x42ddb0),
 *   then clears both fields to NULL.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (64/64 B, 0 differing, 2 relocs), lawcheck
 *   --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Obj43b040 {
    char pad0[0x2184];
    void *field_2184;
    void *field_2188;
} Obj43b040;

extern void __fastcall fn_42ddb0(void *p);

void __fastcall t_43b040(Obj43b040 *self)
{
    if (self->field_2184 != 0) {
        fn_42ddb0(self->field_2184);
    }
    if (self->field_2188 != 0) {
        fn_42ddb0(self->field_2188);
    }
    self->field_2184 = 0;
    self->field_2188 = 0;
}
