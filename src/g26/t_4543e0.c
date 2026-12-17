/*
 * probes/r_4543e0/READABLE.c -- Clean C reconstruction of 0x004543e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004543e0..0x00454405 (37 B code / 48 B span, TU 26, GAME)
 * - Semantics: If flag bit 0x40 is set in g_00a5c7b4, check g_00a5c7b8:
 *   if it equals 2, clear bit 0x40; otherwise reset g_00a5c7b8 to 0.
 *   If bit 0x40 is not set, do nothing.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN, verify.py PLANT OK.
 */

extern unsigned char g_00a5c7b4;
extern int g_00a5c7b8;

void __fastcall t_4543e0(void)
{
    if (g_00a5c7b4 & 0x40) {
        if (g_00a5c7b8 == 2) {
            g_00a5c7b4 &= 0xBF;
        } else {
            g_00a5c7b8 = 0;
        }
    }
}
