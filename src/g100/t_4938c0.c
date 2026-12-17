/*
 * probes/r_4938c0/cand.c -- Clean C reconstruction of 0x004938c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004938c0..0x004938eb (43 B code / 48 B span, 5 NOP pad)
 * - Semantics: Calls vtable slot 9 (offset +0x24) on self once with arg 1,
 *   then sets self->field10 to 100 or 200 depending on whether self->fieldC is zero.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj4938c0 {
    char pad0[4];
    void **vptr;      /* +0x04 */
    char pad8[4];     /* +0x08 */
    int fieldC;       /* +0x0C */
    int field10;      /* +0x10 */
} Obj4938c0;

void __fastcall t_4938c0(Obj4938c0 *self)
{
    int i;
    for (i = 1; i > 0; i--) {
        ((void (__fastcall *)(Obj4938c0 *, int))self->vptr[9])(self, i);
    }

    {
        int v = self->fieldC;
        self->field10 = (v != 0) ? 200 : 100;
    }
}
