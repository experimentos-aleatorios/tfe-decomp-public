/*
 * probes/r_44e240/READABLE.c -- Clean C reconstruction of 0x0044e240 (17 B + 15 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e240..0x0044e260 (TU 25).
 * - Semantics: zeroes 16 DWORDs (64 bytes) at global array 0x00a2d460.
 * - Leaf, __fastcall, no params. Compiles to rep stosd pattern.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 17 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned int g_00a2d460[16];

void __fastcall t_44e240(void)
{
    int i;
    for (i = 0; i < 16; i++) {
        g_00a2d460[i] = 0;
    }
}
