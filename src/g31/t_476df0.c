/*
 * src/g31/t_476df0.c -- Clean C reconstruction of 0x00476df0 (4 B code / 12 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00476df0 (TU 31, GAME), 4 bytes of code followed by 12 NOP pad.
 * - Semantics: __fastcall member accessor -- returns the 32-bit value at offset
 *   0x18 of the object passed in ECX (this->field18), then returns to caller.
 * - Inputs: ECX = this pointer (SomeObject *).  Output: EAX = this->field18.
 * - Globals/strings/IAT/callees: none (leaf).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span (4 code + 12 pad), 0 differing bytes,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct SomeObject {
    char pad0[0x18];
    int field18;
} SomeObject;

int __fastcall t_476df0(SomeObject *this)
{
    return this->field18;
}
