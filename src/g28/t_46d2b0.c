/*
 * probes/r_46d2b0/READABLE.c -- Clean C reconstruction of 0x0046d2b0 (1 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d2b0 (GAME region, TU 28), 1-byte body `ret` plus 15 NOP
 *   padding bytes to a 16-byte boundary.
 * - Semantics: empty stub / no-op leaf function: takes no arguments, returns nothing.
 *   5 direct callers simply `call` it as a do-nothing hook (placeholder for a
 *   platform-specific action).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (built=16, target_code=1, differing=0), lawcheck
 *   --strict-code CLEAN, verify.py --plant PLANT OK.
 */

void __fastcall t_46d2b0(void)
{
}
