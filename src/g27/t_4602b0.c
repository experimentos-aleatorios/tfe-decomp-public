/*
 * probes/r_4602b0/READABLE.c -- Clean C reconstruction of 0x004602b0 (4 B / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004602b0..0x004602c0 (TU 27).
 * - Semantics: Trivial inline getter. Receives a pointer in ECX and returns the
 *   32-bit field at offset 0x20 from it. Single `mov 0x20(%ecx),%eax; ret`.
 * - Inputs: pointer-like object (struct with a 0x20-byte-prefixed int field).
 * - Output: EAX = value read from *(int *)((char *)obj + 0x20).
 * - Globals/structs: none. Callee of nothing, leaf function.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct ObjWithIntAt20 {
    unsigned char pad0[0x20];
    int value;
} ObjWithIntAt20;

int __fastcall t_4602b0(ObjWithIntAt20 *obj)
{
    return obj->value;
}