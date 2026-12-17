/*
 * src/game/t_4969a0.c -- Clean C reconstruction of 0x004969a0 (6 B code + 10 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004969a0..0x004969af (TU 101, GAME).
 * - Semantics: Leaf function that returns the constant 1000000 (0x000f4240);
 *   no arguments, globals, calls, or imports are used.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

int __fastcall t_4969a0(void)
{
    return 1000000;
}
