/*
 * probes/r_434de0/READABLE.c -- Clean C reconstruction of 0x00434de0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00434de0..0x00434e2d (77 B code / 80 B span, TU 18).
 * - Semantics: Early-outs if global g_004b5c58 flags include 0x10343610 or
 *   if object flags at +0x248 include 0x00780000. Otherwise computes two
 *   offsets from g_00a31f90 (base+0xA2C, base+0xA30) and calls fn_434c00;
 *   if it returns nonzero, calls fn_434c90 on the object.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

extern int g_00a31f90;
extern int *g_004b5c58;

extern int __fastcall fn_434c00(void *a, void *b, int c, int d);
extern void __fastcall fn_434c90(void *obj);

void __fastcall t_434de0(void *obj, void *a2, void *a3)
{
    int base;

    base = g_00a31f90;
    if ((*g_004b5c58 & 0x10343610) != 0)
        return;
    if (((unsigned int *)obj)[0x248 / 4] & 0x780000)
        return;
    if (fn_434c00(a2, a3, base + 0xA2C, base + 0xA30))
        fn_434c90(obj);
}
