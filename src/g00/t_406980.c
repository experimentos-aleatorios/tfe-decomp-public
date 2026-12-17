/*
 * probes/r_406980/READABLE.c -- Clean C reconstruction of 0x00406980 (6 B code + 10 B padding = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406980..0x00406990 (TU 0).
 * - Semantics: Returns the 32-bit value stored at global 0x004c63ac.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern int g_004c63ac;

int __fastcall t_406980(void)
{
    return g_004c63ac;
}
