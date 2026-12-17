/*
 * probes/r_4582c0/READABLE.c -- Clean C reconstruction of 0x004582c0 (16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004582c0..0x004582d0 (GAME / TU 26, 4 direct callers).
 * - Semantics: two parameterless engine-side subroutines are invoked in order.
 *   The first call (0x0046c6b0) is fire-and-forget (EAX discarded); the second
 *   (0x0046c640) produces an int whose low byte is returned, hence the observed
 *   `and $0xff,%eax` before `ret`.
 * - Inputs: none.  Outputs: unsigned 8-bit status/selector widened to int EAX.
 * - Globals/structs: none.  Imports: none.  Strings: none.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes (2 relocs), lawcheck --strict-code
 *   CLEAN, verify.py --plant -> PLANT OK.
 */

extern void __fastcall fn_46c6b0(void);
extern int __fastcall fn_46c640(void);

int __fastcall t_4582c0(void)
{
    fn_46c6b0();
    return fn_46c640() & 0xff;
}
