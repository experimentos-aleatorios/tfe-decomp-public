/*
 * probes/r_459ee0/READABLE.c -- Clean C reconstruction of 0x00459ee0 (20 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459ee0..0x00459f00 (TU 26, 20 B code + 12 B nop padding).
 * - Semantics: Returns the int at offset 0xEC of the object pointed to by
 *   g_005ea754, or -1 if the global pointer is NULL.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj459ee0 {
    unsigned char pad[0xec];
    int field_ec;
} Obj459ee0;

extern Obj459ee0 *g_005ea754;

int __fastcall t_459ee0(void)
{
    Obj459ee0 *p;

    p = g_005ea754;
    if (p == 0) {
        return -1;
    }
    return p->field_ec;
}
