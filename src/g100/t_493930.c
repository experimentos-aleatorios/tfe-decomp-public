/*
 * probes/r_493930/READABLE.c -- Clean C reconstruction of 0x00493930
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493930..0x00493947 (23 B code / 32 B span, TU 100, GAME).
 * - Semantics: Invokes the first virtual slot from this->vtable (at this+4) with
 *   args (a2=0, a3=0x118), then clears a dword field at offset 0x114 in the
 *   returned object.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj493930 {
    char pad0[4];
    void *(__fastcall **vtable)(struct Obj493930 *self, int a2, unsigned int a3);
} Obj493930;

void __fastcall t_493930(Obj493930 *self)
{
    char *ret;

    ret = (char *)self->vtable[0](self, 0, 0x118);
    *(int *)(ret + 0x114) = 0;
}
