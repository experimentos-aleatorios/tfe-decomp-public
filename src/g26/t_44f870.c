/*
 * probes/r_44f870/READABLE.c -- Clean C reconstruction of 0x0044f870 (56 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044f870..0x0044f8a8 (TU 26, GAME).
 * - Semantics: Computes wrapped signed delta (a-b) in 12-bit angle space
 *   (mod 0x1000), shifts it right by `shift`, and adds back b.
 *   Returns b + ((wrapped_delta) >> shift). Used for angular interpolation.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 56 B code, 0 differing bytes, lawcheck CLEAN,
 *   PLANT OK.
 */

int __fastcall t_44f870(int a, int b, int shift)
{
    int delta;

    delta = (a - b) & 0xFFF;
    if (delta <= -2048) {
        delta += 0x1000;
    } else if (delta >= 0x7FF) {
        delta -= 0x1000;
    }
    return b + (delta >> shift);
}
