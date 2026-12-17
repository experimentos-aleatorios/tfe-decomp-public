/*
 * probes/r_469670/READABLE.c -- Clean C reconstruction of 0x00469670 (1 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469670..0x00469680 (TU 28, GAME).
 * - Semantics: Empty leaf function; body is a single `ret` (0xC3). The remaining
 *   15 bytes of the span are 0x90 NOP alignment padding up to the next function.
 * - Inputs/outputs: none. No globals, no callees, no imports, no strings.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

void __fastcall t_469670(void)
{
}