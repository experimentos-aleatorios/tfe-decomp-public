/*
 * probes/r_472770/READABLE.c -- Clean C reconstruction of 0x00472770 (50 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472770 (TU 31, GAME).
 * - Semantics: If self->field_578 is non-null, calls fn_472860 then fn_45ee00
 *   on it, clears the field, and returns 1; otherwise returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj472770 {
    char pad0[0x578];
    void *field_578;
} Obj472770;

extern void __fastcall fn_472860(void *p);
extern void __fastcall fn_45ee00(void *p);

int __fastcall t_472770(Obj472770 *self)
{
    void *p;

    p = self->field_578;
    if (p == 0) {
        return 0;
    }

    fn_472860(p);
    fn_45ee00(self->field_578);
    self->field_578 = 0;
    return 1;
}
