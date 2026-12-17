/*
 * src/.../t_458530.c -- Clean C reconstruction of PC.EXE 0x00458530 (10 B code, 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458530 (region GAME / TU 26), leaf function, no callers.
 * - Semantics: zeroes the 16-bit global word at VA 0x0053584c and returns. The only
 *   side effect is the single 2-byte store (the word is written, not just read).
 * - Inputs/outputs: none (void, no arguments); returns immediately after the store.
 * - Globals: g_0053584c -- the 2 B slot at 0x0053584c, declared as unsigned short so the
 *   store is a 16-bit write (movw $0, 0x53584c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant OK.
 */

extern unsigned short g_0053584c;

void __fastcall t_458530(void)
{
    g_0053584c = 0;
}
