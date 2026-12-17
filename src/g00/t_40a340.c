/*
 * src/g00/t_40a340.c -- Clean C reconstruction of 0x0040a340 (33 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040a340..0x0040a370 (TU 0, GAME, leaf).
 * - Semantics: Returns 0 if self->f_1e8 equals self->f_a8 or self->f_a0, else 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entity_40a340 {
    char pad0[0xa0];
    int f_a0;
    int pad1;
    int f_a8;
    char pad2[0x1e8 - 0xac];
    int f_1e8;
} Entity_40a340;

int __fastcall t_40a340(Entity_40a340 *self)
{
    int a = self->f_1e8;
    if (a == self->f_a8 || a == self->f_a0) {
        return 0;
    }
    return 1;
}
