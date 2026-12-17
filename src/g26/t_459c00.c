/*
 * probes/r_459c00/READABLE.c -- Clean C reconstruction of 0x00459c00 (73 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459c00..0x00459c49 (TU 26, 73 B code / 80 B span).
 * - Semantics: Sets g_0054595c to a clamped short value (0 <= val < g_00545960),
 *   saving the previous g_0054595c into g_00545968. No-op if value unchanged.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_0054595c;
extern int g_00545960;
extern int g_00545968;

void __fastcall t_459c00(short val)
{
    int old;
    int max;

    old = g_0054595c;
    if ((int)val == old) {
        return;
    }

    if (val < 0) {
        val = 0;
    }

    max = g_00545960;
    if ((int)val >= max) {
        val = (short)(max - 1);
    }

    g_00545968 = old;
    g_0054595c = (int)val;
}
