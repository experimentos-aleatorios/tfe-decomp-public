/*
 * probes/r_499b20/READABLE.c -- Clean C reconstruction of 0x00499b20 (66 B + 14 B pad = 80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499b20..0x00499b70 (TU 101, GAME).
 * - Semantics: forwards render/draw data from two objects to fn_4969e0 and fn_499ac0.
 *   Calls fn_4969e0(c, 0, d, 0, a->field_e4, a->field_18), then
 *   fn_499ac0(d, a->field_e4, a->field_18, b->field_1c << 3).
 * - Calling convention: __fastcall (ecx=a, edx=b, stack: c, d), callee cleans 8 bytes (ret 0x8).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT: PASS (built=80, target_span=80, differing=0),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct ObjA {
    char pad0[0x18];
    int field_18;
    char pad1c[0xc8];
    int field_e4;
} ObjA;

typedef struct ObjB {
    char pad0[0x1c];
    int field_1c;
} ObjB;

extern void __fastcall fn_4969e0(int a, int b, int c, int d, int e, int f);
extern void __fastcall fn_499ac0(int a, int b, int c, int d);

void __fastcall t_499b20(ObjA *a, ObjB *b, int c, int d)
{
    fn_4969e0(c, 0, d, 0, a->field_e4, a->field_18);
    fn_499ac0(d, a->field_e4, a->field_18, b->field_1c << 3);
}
