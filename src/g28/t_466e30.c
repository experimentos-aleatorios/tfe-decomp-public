/*
 * probes/r_466e30/READABLE.c -- Clean C reconstruction of 0x00466e30 (19 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466e30..0x00466e43 (TU 28, 19 B code + 13 B align nop padding).
 * - Semantics: Scales a float input by g_004aa3d0 and subtracts g_004aa3d4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern const float g_004aa3d0;
extern const float g_004aa3d4;

float __fastcall t_466e30(float x)
{
    return x * g_004aa3d0 - g_004aa3d4;
}
