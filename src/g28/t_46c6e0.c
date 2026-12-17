/*
 * probes/r_46c6e0/READABLE.c -- Clean C reconstruction of 0x0046c6e0 (26 B + 6 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c6e0..0x0046c700 (TU 28, GAME).
 * - Semantics: Validates and stores an integer mode/index in global g_00a8674c.
 *   If the argument is in [0, 2], it is stored; otherwise 0 is stored.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern int g_00a8674c;

void __fastcall t_46c6e0(int value)
{
    if (value >= 0 && value <= 2) {
        g_00a8674c = value;
    } else {
        g_00a8674c = 0;
    }
}
