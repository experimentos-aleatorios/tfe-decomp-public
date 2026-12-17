/*
 * probes/r_44ef00/READABLE.c -- Clean C reconstruction of 0x0044ef00 (41 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044ef00..0x0044ef29 (TU 25, 41 B code / 48 B span).
 * - Semantics: Copies three 16-bit globals from 0x00546b84/88/8c to
 *   0x00546b7c/7e/80.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   PLANT OK.
 */

extern short g_00546b7c;
extern short g_00546b7e;
extern short g_00546b80;
extern short g_00546b84;
extern short g_00546b88;
extern short g_00546b8c;

void __fastcall t_44ef00(void)
{
    g_00546b7c = g_00546b84;
    g_00546b7e = g_00546b88;
    g_00546b80 = g_00546b8c;
}
