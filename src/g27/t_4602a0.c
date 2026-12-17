/*
 * probes/r_4602a0/cand.c -- Clean C reconstruction of 0x004602a0 (4 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004602a0..0x004602a4 (TU 27, GAME).
 * - Semantics: Trivial inline accessor. Receives the object pointer in ECX and
 *   returns the 32-bit field at offset 0x1C from it. Single
 *   `mov 0x1c(%ecx),%eax; ret`; leaf function with no globals, strings or IAT use.
 * - Inputs: pointer to an object whose +0x1C member is an int.
 * - Output: EAX = *(int *)((char *)obj + 0x1c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 *   The 12 trailing NOPs are the linker's alignment padding up to the 16-byte span.
 * - Verification: screen PASS (built=16, target_code=4, differing=0, relocs=0),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct ObjWithIntAt1C {
    unsigned char pad0[0x1c];
    int value;
} ObjWithIntAt1C;

int __fastcall t_4602a0(ObjWithIntAt1C *obj)
{
    return obj->value;
}
