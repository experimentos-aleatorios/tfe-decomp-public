/*
 * probes/r_469220/READABLE.c -- Clean C reconstruction of 0x00469220 (19 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469220..0x00469233 (TU 28, 19 B code / 32 B span).
 * - Semantics: scales a float global by a float constant and stores the result
 *   into another float global: g_0069e284 = g_004b7d30 * g_004aa400.
 * - Globals: g_004b7d30 (float, source), g_004aa400 (float, scale factor),
 *   g_0069e284 (float, destination).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 19 B code, 0 differing, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern float g_004aa400;
extern float g_004b7d30;
extern float g_0069e284;

void __fastcall t_469220(void)
{
    g_0069e284 = g_004b7d30 * g_004aa400;
}
