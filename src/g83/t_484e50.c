/*
 * probes/r_484e50/READABLE.c -- Clean C reconstruction of 0x00484e50 (43 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484e50..0x00484e7b (TU 83, GAME).
 * - Semantics: Clamps input to [1,100]. For values < 50 returns 5000/value;
 *   for values >= 50 returns (100-value)*2.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B (43 B code + 5 B align), 0 differing bytes, lawcheck --strict-code CLEAN.
 */

int __fastcall t_484e50(int value)
{
    if (value <= 0) {
        value = 1;
    }
    if (value > 100) {
        value = 100;
    }
    if (value < 50) {
        return 5000 / value;
    }
    return (100 - value) * 2;
}
