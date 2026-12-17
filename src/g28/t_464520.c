/*
 * probes/r_464520/cand.c -- Clean C reconstruction of 0x00464520 (38 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464520..0x00464546 (TU 28, 38 B code + 10 B NOP padding).
 * - Semantics: __fastcall method on ecx object; stores 3 stack args into fields at
 *   +0x3BC, +0x3C0, +0x3C4. Write order matches target: 0x3BC=a1, 0x3C4=a3, 0x3C0=a2.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj464520 {
    unsigned char pad0[0x3BC];
    int field_3BC;
    int field_3C0;
    int field_3C4;
} Obj464520;

int __fastcall t_464520(Obj464520 *self, void *edx_dummy, int a1, int a2, int a3)
{
    (void)edx_dummy;
    self->field_3BC = a1;
    self->field_3C0 = a2;
    self->field_3C4 = a3;
    return 1;
}
