/*
 * src/g14/t_42e9c0.c -- Clean C reconstruction of 0x0042e9c0 (144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e9c0..0x0042ea50 (TU 14, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

int __fastcall t_42e9c0(int a, int d)
{
    int r;
    if (a & 2) {
        int t = 2400 - d;
        t = t * t / 2400;
        r = t * 9830 / 2400;
    } else {
        r = d * 9830 / 2400;
        r = 9830 - r;
    }
    if (r < 0) r = 0;
    if (r > 9830) r = 9830;
    return r;
}
