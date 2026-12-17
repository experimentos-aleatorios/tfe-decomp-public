/*
 * probes/r_47eea0/READABLE.c -- Clean C reconstruction of 0x0047eea0 (19 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047eea0..0x0047eeb3 (TU 81, 19 B code / 32 B span).
 * - Semantics: scales a float by a constant factor and subtracts a constant offset,
 *   returning the result in st(0): return x * g_004aa5e8 - g_004aa5ec.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, plant OK.
 */

extern float g_004aa5e8;
extern float g_004aa5ec;

float __fastcall t_47eea0(float x)
{
    return x * g_004aa5e8 - g_004aa5ec;
}
