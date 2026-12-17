/*
 * probes/r_449680/READABLE.c -- Clean C reconstruction of 0x00449680 (86 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00449680..0x004496e0 (TU 24, GAME).
 * - Semantics: Tests a byte field at +0x2F2 against a whitelist of values;
 *   returns 1 for {17,20,21,22,30,36,38}, 0 otherwise. Direct callers: 2.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 86 B code, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Obj449680 {
    unsigned char pad[0x2f2];
    unsigned char field_2f2;
} Obj449680;

int __fastcall t_449680(Obj449680 *self)
{
    switch (self->field_2f2) {
    case 17:
    case 20:
    case 21:
    case 22:
    case 30:
    case 36:
    case 38:
        return 1;
    default:
        return 0;
    }
}
