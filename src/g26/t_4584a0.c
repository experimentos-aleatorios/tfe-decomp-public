/*
 * probes/r_4584a0/READABLE.c -- Clean C reconstruction of 0x004584a0 (11 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004584a0..0x004584af (TU 26, GAME region).
 * - Semantics: Clears global dword at 0x00534a58 to zero. Leaf function, no callees.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00534a58;

void __fastcall t_4584a0(void)
{
    g_00534a58 = 0;
}
