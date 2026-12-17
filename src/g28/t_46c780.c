/*
 * probes/r_46c780/READABLE.c -- Clean C reconstruction of 0x0046c780
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c780..0x0046c7c0 (56 B code + 8 B align = 64 B span, TU 28).
 * - Semantics: Zeroes three 16-dword arrays and three scalar dwords (game state reset/init).
 * - Globals: g_0079f010[16], g_007a0158[16], g_007a01a0[16], g_007a0150, g_007a0198, g_007a01e0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (64/64 B, 0 differing, lawcheck --strict-code CLEAN), verify PLANT OK.
 */

extern int g_0079f010[16];
extern int g_007a0150;
extern int g_007a0158[16];
extern int g_007a0198;
extern int g_007a01a0[16];
extern int g_007a01e0;

void __fastcall t_46c780(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        g_007a01a0[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        g_007a0158[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        g_0079f010[i] = 0;
    }

    g_007a0150 = 0;
    g_007a0198 = 0;
    g_007a01e0 = 0;
}
