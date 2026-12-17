/*
 * src/g00/t_40cff0.c -- Clean C reconstruction of 0x0040cff0 (18 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040cff0..0x0040d010 (TU 0, GAME, leaf).
 * - Semantics: Returns unsigned short LUT entry g_004ae9c0[(x >> 4) & 0xfff].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned short g_004ae9c0[];

unsigned short __fastcall t_40cff0(int x)
{
    return g_004ae9c0[(x >> 4) & 0xfff];
}
