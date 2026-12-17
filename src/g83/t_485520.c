/*
 * probes/r_485520/READABLE.c -- Clean C reconstruction of 0x00485520 (27 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00485520..0x0048553b (TU 83).
 * - Semantics: Destructor-like routine. Calls the virtual method at vtable slot 2
 *   (+0x8) on `this`, then calls fn_4938f0(this) for member/subobject cleanup,
 *   then calls fn_49c990(1) (cdecl, e.g. operator delete with flag).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct T485520 {
    void (**vtable)(void);
} T485520;

extern void __fastcall fn_4938f0(T485520 *self);
extern void __cdecl fn_49c990(int arg);

void __fastcall t_485520(T485520 *self)
{
    ((void (__fastcall *)(T485520 *))self->vtable[2])(self);
    fn_4938f0(self);
    fn_49c990(1);
}
