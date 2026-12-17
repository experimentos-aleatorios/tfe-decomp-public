/*
 * probes/r_472ef0/READABLE.c -- Clean C reconstruction of 0x00472ef0 (34 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472ef0..0x00472f20 (TU 31, GAME).
 * - Semantics: returns the number of consecutive 1-bits in the lowest contiguous
 *   run of set bits in the input (0 if input is 0). Skips trailing zeros, then
 *   counts consecutive ones.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

int __fastcall t_472ef0(unsigned int x)
{
    int n;

    n = 0;
    if (x != 0) {
        if ((x & 1) == 0) {
            do {
                x >>= 1;
            } while ((x & 1) == 0);
        }
        n = 0;
        if (x & 1) {
            do {
                x >>= 1;
                n++;
            } while (x & 1);
        }
    }
    return n;
}
