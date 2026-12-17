/*
 * probes/r_471f80/READABLE.c -- Clean C reconstruction of 0x00471f80 (30 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471f80..0x00471f9e (TU 30, 30 B code / 32 B span).
 * - Semantics: __fastcall method on an object; returns 20 if field_568 or
 *   field_564 is nonzero, else 0. The second test uses neg/sbb/and to
 *   materialize 0 or 20 without a branch.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Obj471f80 {
    char pad0[0x564];
    int field_564;
    int field_568;
} Obj471f80;

int __fastcall t_471f80(Obj471f80 *obj)
{
    if (obj->field_568)
        return 20;
    if (obj->field_564)
        return 20;
    return 0;
}
