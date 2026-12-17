/*
 * probes/r_4409f0/READABLE.c -- Clean C reconstruction of 0x004409f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004409f0..0x00440a07 (24 B code / 32 B span, TU 23).
 * - Semantics: If arg != -1, stores arg to g_00a2da50 and sets g_004c6410 to (arg != 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 24/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a2da50;
extern int g_004c6410;

void __fastcall t_4409f0(int value)
{
    if (value != -1) {
        g_00a2da50 = value;
        g_004c6410 = (value != 0);
    }
}
