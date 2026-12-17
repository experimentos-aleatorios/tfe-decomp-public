/*
 * src/g26/t_459f70.c -- Clean C reconstruction of 0x00459f70 (7 B + 9 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459f70..0x00459f7f (TU 26).
 * - Semantics: Returns the 16-bit value stored in the global at 0x004b5e90.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned short g_004b5e90;

unsigned short __fastcall t_459f70(void)
{
    return g_004b5e90;
}
