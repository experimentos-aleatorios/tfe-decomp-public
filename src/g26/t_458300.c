/*
 * probes/r_458300/READABLE.c -- Clean C reconstruction of 0x00458300 (1 B code, 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458300..0x00458310 (GAME region, TU 26).
 * - Semantics: Leaf "empty" stub: the function body is a single `ret`.
 *   The remaining 15 bytes of the span are `nop` alignment padding to the
 *   next 16-byte boundary (25 direct callers treat it as a no-op hook).
 * - Inputs/outputs: none (void fastcall, no globals touched, no callees,
 *   no IAT imports, no strings).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen built=16 / target_code=1 / target_span=16, differing=0;
 *   lawcheck --strict-code CLEAN; verify.py --plant PLANT OK.
 */

void __fastcall t_458300(void)
{
}
