/*
 * probes/r_4387e0/READABLE.c -- Clean C reconstruction of 0x004387e0 (54 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004387e0..0x00438816 (TU 19, GAME).
 * - Semantics: Computes a target value from g_00a36684 (0xF0 if nonzero, then
 *   decrements it; 0 otherwise). Updates g_00a371c0 toward the target: snaps
 *   up when the target is greater than the current value, otherwise eases down
 *   by adding (target - current) / 4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_00a36684;
extern int g_00a371c0;

void __fastcall t_4387e0(void)
{
    int target;
    int current;

    if (g_00a36684 != 0) {
        g_00a36684--;
        target = 0xF0;
    } else {
        target = 0;
    }

    current = g_00a371c0;
    if (target > current) {
        g_00a371c0 = target;
    } else {
        g_00a371c0 += (target - current) >> 2;
    }
}
