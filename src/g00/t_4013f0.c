/*
 * probes/r_4013f0/READABLE.c -- Clean C reconstruction of 0x004013f0 (11 B + 5 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004013f0..0x00401400 (TU 0).
 * - Semantics: Writes 0x80 to the 16-bit word pointed at by ECX and the 16-bit word
 *   pointed at by EDX. Leaf function, __fastcall (ECX, EDX).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

void __fastcall t_4013f0(short *a, short *b)
{
    *a = 0x80;
    *b = 0x80;
}
