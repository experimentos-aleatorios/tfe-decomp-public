/*
 * probes/r_473a90/READABLE.c -- Clean C reconstruction of 0x00473a90 (45 B code + 3 B align = 48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00473a90..0x00473ac0 (TU 31, GAME).
 * - Semantics: Byte-lookup difference. Reads one byte from each of two byte
 *   buffers (args a, b), uses each byte as an index into a 3-byte-stride table
 *   whose base pointer lives at global g_007a1220, and returns
 *   table[*a * 3] - table[*b * 3].
 * - Inputs: two pointers to unsigned char (arg1 = a, arg2 = b).
 * - Output: int = table[*a * 3] - table[*b * 3].
 * - Globals: g_007a1220 is a pointer to the 3-byte-stride lookup table.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned char *g_007a1220;

int __cdecl t_473a90(unsigned char *a, unsigned char *b)
{
    return g_007a1220[*a * 3] - g_007a1220[*b * 3];
}