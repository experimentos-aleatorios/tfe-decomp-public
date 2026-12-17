/*
 * probes/r_459f80/READABLE.c -- Clean C reconstruction of 0x00459f80 (49 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459f80..0x00459fb1 (TU 26, 49 B code / 64 B span).
 * - Semantics: Clamps a signed 16-bit value to [0, 0x80] and stores the
 *   sign-extended result into global g_004b5e90.
 * - Input: cx = signed 16-bit value (__fastcall).
 * - Output: g_004b5e90 = clamped value (sign-extended to int).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_004b5e90;

void __fastcall t_459f80(short v)
{
    if (v < 0)
        v = 0;
    if (v > 0x80)
        v = 0x80;
    g_004b5e90 = v;
}
