/*
 * src/g00/t_496990.c -- Clean C reconstruction of 0x00496990 (13 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496990..0x004969a0 (TU 101, GAME region).
 * - Semantics: reads a field at offset 0x0c from the second (EDX-passed)
 *   fastcall argument and forwards it as the sole cdecl argument of
 *   fn_49d8f0, then balances the stack and returns.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes; lawcheck --strict-code CLEAN;
 *   verify.py --plant PLANT OK.
 */

typedef struct SomeObject {
    unsigned char pad0[12];
    int field0c;
} SomeObject;

extern void __cdecl fn_49d8f0(int arg);

void __fastcall t_496990(int unused, SomeObject *self)
{
    fn_49d8f0(self->field0c);
}
