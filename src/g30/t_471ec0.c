/*
 * probes/r_471ec0/READABLE.c -- Clean C reconstruction of 0x00471EC0 (11 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471EC0..0x00471ECB (GAME, TU 30); 11 B code + 5 B NOP padding.
 * - Semantics: Leaf reset routine -- stores 0 into the single global dword at 0x00A86738
 *   (clears whatever mode/selection/owner handle that slot holds). Takes no arguments
 *   and returns nothing; the two direct callers rely only on this side effect.
 * - Codegen: `movl $0x0, 0xa86738` + `ret` -- the /Gr __fastcall void() form with a
 *   single absolute reloc against g_00a86738, exactly as emitted here.
 * - Globals: g_00a86738 (int, written with 0).
 * - Callees: none (leaf). IAT imports: none. Strings: none.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0, relocs=1), policy CLEAN, verify --plant PLANT OK.
 */

extern int g_00a86738;

void __fastcall t_471ec0(void)
{
    g_00a86738 = 0;
}
