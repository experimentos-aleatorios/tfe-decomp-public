/*
 * probes/r_4969b0/READABLE.c -- Clean C reconstruction of 0x004969b0 (12 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004969b0, a leaf helper using the __fastcall register convention.
 * - Semantics: returns (value + divisor - 1) / divisor, i.e. integer ceil-division of
 *   the first argument by the second; ECX holds value and EDX holds divisor.
 * - Inputs/outputs: two signed int parameters, signed int result in EAX.
 * - Globals/structs/IAT/strings: none.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing code bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

int __fastcall t_4969b0(int value, int divisor)
{
    return (value + divisor - 1) / divisor;
}
