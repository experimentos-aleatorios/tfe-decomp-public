/*
 * probes/r_45fff0/READABLE.c -- Clean C reconstruction of 0x0045fff0 (4 B / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045fff0..0x0045fff4 (TU 27, GAME region).
 * - Semantics: Inline accessor that returns the 32-bit field at offset 0x14
 *   of the struct pointed to by the first __fastcall argument (ECX).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 4/4 B code, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Obj45fff0 {
    unsigned char pad[0x14];  /* preceding 20 bytes of the object layout */
    int field_14;             /* 32-bit value read by the accessor */
} Obj45fff0;

int __fastcall t_45fff0(Obj45fff0 *p)
{
    return p->field_14;
}
