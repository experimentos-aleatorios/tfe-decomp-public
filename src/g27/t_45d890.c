/*
 * probes/r_45d890/READABLE.c -- Clean C reconstruction of 0x0045d890 (8 B code + 8 B pad = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045d890..0x0045d898 (GAME region, TU 27), leaf function.
 * - Semantics: guarded 32-bit field setter.  `this` arrives in ECX, the new value in EDX
 *   (fastcall member-setter shape).  If `this` is non-NULL the dword at offset 0x24 is
 *   overwritten with the value; a NULL `this` is a no-op.
 * - I/O: in  = (this: object pointer, value: dword); out = writes this->field_24.
 * - Structs/globals: none referenced beyond the local object layout (pad[0x24], dword field).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen built=16 target_span=16 differing=0 (lawcheck CLEAN),
 *   verify.py --plant -> PLANT OK.
 */

typedef struct Obj45d890 {
    unsigned char pad00[0x24];
    long field_24;
} Obj45d890;

void __fastcall t_45d890(Obj45d890 *this, long value)
{
    if (this != 0) {
        this->field_24 = value;
    }
}
