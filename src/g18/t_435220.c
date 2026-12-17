/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435220..0x00435240 (TU 18, GAME).
 * - Semantics: Stores byte `a` into a stride-4 byte table at 0x00A37200,
 *   indexed by `(b & 0xFF) * 4 + g_00A37246`.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned char g_00a37200[];
extern unsigned char g_00a37246;

void __fastcall t_435220(unsigned char a, unsigned char b)
{
    g_00a37200[(b & 0xFF) * 4 + g_00a37246] = a;
}
