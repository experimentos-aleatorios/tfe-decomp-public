/*
 * probes/r_4635d0/READABLE.c -- Clean C reconstruction of 0x004635d0 (20 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004635d0..0x004635e4 (TU 28, GAME).
 * - Semantics: __fastcall wrapper; reads this+8 and this+4, decrements both,
 *   and calls fn_463500(ecx=this, edx=0, stack args: 0, field4-1, field8-1).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj4635d0 {
    unsigned char pad0[4];
    int field4;
    int field8;
} Obj4635d0;

extern void __fastcall fn_463500(Obj4635d0 *self, int a2, int a3, int a4, int a5);

void __fastcall t_4635d0(Obj4635d0 *self)
{
    fn_463500(self, 0, 0, self->field4 - 1, self->field8 - 1);
}
