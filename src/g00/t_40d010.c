/*
 * probes/r_40d010/READABLE.c -- Clean C reconstruction of 0x0040d010 (24 B code + 8 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040d010..0x0040d02f (TU 0, GAME region).
 * - Semantics: takes one int argument in ECX (__fastcall), subtracts 0x3ff8 (16376),
 *   arithmetically shifts the result right by 4 bits, keeps the low 12 bits as an
 *   index, and returns the corresponding signed 16-bit entry of the table at
 *   0x004ae9c0 in AX.
 * - Global: extern short g_004ae9c0[] (16-bit lookup table, indexed 0..0x0fff).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes (24 B code + 8 NOP padding),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern short g_004ae9c0[];

short __fastcall t_40d010(int x)
{
    int i = (x - 16376) >> 4;
    i &= 0x0fff;
    return g_004ae9c0[i];
}
