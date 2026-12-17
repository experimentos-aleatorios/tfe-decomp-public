/*
 * src/g00/t_457840.c -- Clean C reconstruction of 0x00457840 (127 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457840..0x004578bf, TU 26 (GAME).
 * - Semantics: classifies an object from its first two floats against a global
 *   threshold and two __fastcall stack arguments; stores the resulting bitmask
 *   at offset 0x20 of the object.
 * - Inputs: ECX = object pointer, EDX = unused second register argument,
 *   stack argument 1 = integer lower bound for field 0,
 *   stack argument 2 = integer lower bound for field 4.
 * - Global: g_004aa280 is the shared float threshold.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj457840 {
    float f0;
    float f4;
    char pad8[0x18];
    int flags20;
} Obj457840;

extern float g_004aa280;

void __fastcall t_457840(Obj457840 *self, int unused, int arg1, int arg2)
{
    int flags;
    int extra;
    float f4;
    float f0;

    (void)unused;
    f0 = self->f0;
    f4 = self->f4;

    if (f0 < g_004aa280) {
        flags = 1;
    } else if (f0 > (float)arg1) {
        flags = 2;
    } else {
        flags = 0;
    }

    if (f4 < g_004aa280) {
        extra = 4;
    } else if ((float)arg2 < f4) {
        extra = 8;
    } else {
        extra = 0;
    }

    self->flags20 = flags | extra;
}
