/*
 * probes/r_459ca0/READABLE.c -- Clean C reconstruction of 0x00459ca0 (13 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459ca0..0x00459cb0 (GAME region, TU 26); leaf routine, 1 direct caller.
 * - Semantics: Resets a pair of adjacent dword state slots living at 0x00546940 and 0x00546944
 *   back to zero. The compiler materializes the constant once (xor %eax,%eax) and reuses that
 *   single zero register for both 4-byte absolute stores, then returns with no value and no
 *   stack frame (/Gr __fastcall with no arguments -> bare ret, followed by 3 NOP alignment pad).
 * - Inputs / outputs: none; effect is purely the two global writes.
 * - Globals: g_00546940, g_00546944 (two extern dword slots -> 2 relocations, matching the
 *   two 5-byte mov m32, imm32-encoded stores in the original).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: built span 16 B, target code 13 B, differing=0, relocs=2,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern int g_00546940;
extern int g_00546944;

void __fastcall t_459ca0(void)
{
    g_00546940 = 0;
    g_00546944 = 0;
}
