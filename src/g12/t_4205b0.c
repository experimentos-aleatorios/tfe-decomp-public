/*
 * probes/r_4205b0/READABLE.c -- Clean C reconstruction of 0x004205b0 (52 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004205b0..0x004205f0 (TU 12, leaf).
 * - Semantics: Returns 1 if the byte at offset 0x309 of the structure pointed to by
 *   this+0x18 is one of {0x4a,0x48,0x2e,0x41,0x42,0x46}; otherwise 0. __fastcall (ecx=self).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    char pad[0x18];
    unsigned char *ptr;
} Obj;

int __fastcall t_4205b0(Obj *self)
{
    int c = self->ptr[0x309];
    if (c == 0x4a || c == 0x48 || c == 0x2e ||
        c == 0x41 || c == 0x42 || c == 0x46)
        return 1;
    return 0;
}
