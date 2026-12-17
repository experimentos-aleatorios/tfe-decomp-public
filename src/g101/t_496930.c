/*
 * probes/r_496930/READABLE.c -- Clean C reconstruction of 0x00496930 (92 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496930 (TU 101, GAME).
 * - Semantics: Validates arg2->field_c via fn_49d9b0(field_c, arg4, 0);
 *   on failure stores error 0x40 into self->vtbl+0x14 and calls vtbl[0].
 *   Then reads via fn_49f120(arg3, 1, arg5, field_c); if returned count
 *   differs from arg5, stores error 0x41 and calls vtbl[0].
 * - Calling convention: __fastcall (self in ECX, arg2 in EDX, rest on stack).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj496930 {
    struct Obj496930_vtbl *vtbl;
} Obj496930;

typedef struct Obj496930_vtbl {
    void (__fastcall *fn0)(Obj496930 *self);
    char pad4[0x10];
    int error; /* +0x14 */
} Obj496930_vtbl;

typedef struct Arg2_496930 {
    char pad0[0xc];
    void *field_c;
} Arg2_496930;

extern int __cdecl fn_49d9b0(void *field_c, int arg, int zero);
extern int __cdecl fn_49f120(void *dst, int flag, int count, void *field_c);

void __fastcall t_496930(Obj496930 *self, Arg2_496930 *arg2, void *arg3, int arg4, int arg5)
{
    if (fn_49d9b0(arg2->field_c, arg4, 0) != 0) {
        self->vtbl->error = 0x40;
        self->vtbl->fn0(self);
    }

    if (fn_49f120(arg3, 1, arg5, arg2->field_c) != arg5) {
        self->vtbl->error = 0x41;
        self->vtbl->fn0(self);
    }
}
