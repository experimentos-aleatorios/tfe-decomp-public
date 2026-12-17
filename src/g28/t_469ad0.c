/*
 * probes/r_469ad0/READABLE.c -- Clean C reconstruction of 0x00469ad0 (19 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469ad0..0x00469ae3 (TU 28, 19 B code / 32 B span).
 * - Semantics: Scales a float input by a constant factor and subtracts a constant offset.
 * - Globals: g_004aa40c (scale factor), g_004aa410 (offset).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern float g_004aa40c;
extern float g_004aa410;

float __stdcall t_469ad0(float x)
{
    return x * g_004aa40c - g_004aa410;
}
