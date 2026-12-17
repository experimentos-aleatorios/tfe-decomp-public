/*
 * probes/r_432530/READABLE.c -- Clean C reconstruction of 0x00432530 (65 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00432530..0x00432580 (TU 16, GAME).
 * - Semantics: If flag 0x8000 is set in this+0x294 and the byte at this+0x305
 *   differs from the argument, update this+0x305 to the argument, set this+0x306
 *   to 0x7F, clear bytes at this+0x308/0x309, and clear bits 0x18 in this+0x294.
 * - Inputs: ECX=self (Obj432530*), EDX=value (unsigned int, compared as byte).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (built=80 target_code=65 target_span=80 differing=0),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Obj432530 {
    unsigned char pad0[0x294];
    unsigned int flags294;
    unsigned char pad298[0x305 - 0x298];
    unsigned char b305;
    unsigned char b306;
    unsigned char pad307[1];
    unsigned char b308;
    unsigned char b309;
} Obj432530;

void __fastcall t_432530(Obj432530 *self, unsigned int value)
{
    unsigned int flags;

    flags = self->flags294;
    if (flags & 0x8000u) {
        unsigned int cur = self->b305;
        if (cur != value) {
            unsigned char zero = 0;
            flags &= ~0x18u;
            self->b309 = zero;
            self->b308 = zero;
            self->b305 = (unsigned char)value;
            self->b306 = 0x7f;
            self->flags294 = flags;
        }
    }
}
