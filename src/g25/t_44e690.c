/*
 * probes/r_44e690/READABLE.c -- Clean C reconstruction of 0x0044e690 (33 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e690..0x0044e6b0 (TU 25, 33 B code, 48 B span incl. alignment NOPs).
 * - Semantics: Reads three shorts at offsets 0x40/0x42/0x44 from the first
 *   object, adds 2 to each, and forwards them along with the second parameter
 *   to fn_44e580.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (built=48 target_code=33 target_span=48 differing=0),
 *   lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Obj44e690 {
    unsigned char pad0[0x40];
    short f40;
    short f42;
    short f44;
} Obj44e690;

extern void __fastcall fn_44e580(void *a, int b, int c, int d);

void __fastcall t_44e690(Obj44e690 *obj, void *param)
{
    fn_44e580(param, (int)obj->f40 + 2, (int)obj->f42 + 2, (int)obj->f44 + 2);
}
