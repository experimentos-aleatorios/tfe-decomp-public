/*
 * probes/r_493910/READABLE.c -- Clean C reconstruction of 0x00493910 (23 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493910..0x00493927 (TU 100, 23 B code / 32 B span).
 * - Semantics: __fastcall method on Obj493910 (ECX). Loads vtable at +0x04,
 *   calls vtable[0](self, edx=0, stack 0x84), then clears returned object's
 *   field at +0x80 to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Obj493910 {
    char pad0[4];
    void *(__fastcall **vtable)(void *self, int edx_arg, int stack_arg);
} Obj493910;

typedef struct Ret493910 {
    char pad0[0x80];
    int field_80;
} Ret493910;

void __fastcall t_493910(Obj493910 *self)
{
    Ret493910 *ret;

    ret = (Ret493910 *)self->vtable[0](self, 0, 0x84);
    ret->field_80 = 0;
}
