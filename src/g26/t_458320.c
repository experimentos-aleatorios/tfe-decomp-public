/*
 * probes/r_458320/READABLE.c -- Clean C reconstruction of 0x00458320 (3 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458320..0x00458330 (TU 26, leaf function, no callees/imports).
 * - Semantics: Returns the integer constant 0 (zeroes EAX then returns). Used as a trivial
 *   stub / default callback that yields a neutral zero result.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

int __fastcall t_458320(void)
{
    return 0;
}
