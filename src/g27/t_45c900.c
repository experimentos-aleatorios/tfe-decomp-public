/*
 * probes/r_45c900/READABLE.c -- Clean C reconstruction of 0x0045c900 (65 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c900..0x0045c950 (TU 27, GAME).
 * - Semantics: Cleanup/destroy method on an object with two owned pointers at +0 and +4.
 *   Calls base cleanup (fn_45c800), frees +4 and +0 if non-null via fn_45d840,
 *   then calls fn_472770 and fn_4720c0, clears both fields, returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj45c900 {
    void *field0;
    void *field4;
} Obj45c900;

extern void __fastcall fn_45c800(Obj45c900 *self);
extern void __fastcall fn_45d840(void *ptr);
extern void __fastcall fn_472770(Obj45c900 *self);
extern void __fastcall fn_4720c0(Obj45c900 *self);

int __fastcall t_45c900(Obj45c900 *self)
{
    fn_45c800(self);
    if (self->field4 != 0) {
        fn_45d840(self->field4);
    }
    if (self->field0 != 0) {
        fn_45d840(self->field0);
    }
    fn_472770(self);
    fn_4720c0(self);
    self->field0 = 0;
    self->field4 = 0;
    return 1;
}
