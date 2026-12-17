/*
 * probes/r_41ae10/READABLE.c -- Clean C reconstruction of 0x0041ae10
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041ae10..0x0041ae30 (code 33 B, span 48 B, TU 11).
 * - Semantics: If bit 0x20 of g_00a5c7b4 is not set, set it and copy g_004c6538 into g_00a5c7b0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant OK.
 */

extern int g_004c6538;
extern unsigned short g_00a5c7b4;
extern int g_00a5c7b0;

void __fastcall t_41ae10(void)
{
    if (!(g_00a5c7b4 & 0x20)) {
        g_00a5c7b4 |= 0x20;
        g_00a5c7b0 = g_004c6538;
    }
}
