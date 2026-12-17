/*
 * probes/r_476cc0/READABLE.c -- Clean C reconstruction of 0x00476cc0 (29 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00476cc0..0x00476ce0 (TU 31).
 * - Semantics: Clears a 0xC8-dword (800 dword / 3200 B) buffer at 0x007a1560
 *   twice via rep stosd, i.e. memset(buf, 0, 0x320) performed twice.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned int g_007a1560[0xC8];

void __fastcall t_476cc0(void)
{
    int i;
    for (i = 0; i < 0xC8; i++) {
        g_007a1560[i] = 0;
    }
    for (i = 0; i < 0xC8; i++) {
        g_007a1560[i] = 0;
    }
}
