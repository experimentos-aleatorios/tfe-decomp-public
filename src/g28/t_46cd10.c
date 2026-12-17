/*
 * probes/r_46cd10/READABLE.c -- Clean C reconstruction of 0x0046cd10 (32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046cd10..0x0046cd30 (TU 28, 32 B code / 32 B span).
 * - Semantics: zeroes 0x50 dwords (0x140 bytes) at 0x00a84500, stores 0 into
 *   byte at 0x00a84640, then calls 0x0046d170 with &g_00a84640 in ecx.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned int g_00a84500[0x50];
extern unsigned char g_00a84640;
extern void __fastcall fn_46d170(void *p);

void __fastcall t_46cd10(void)
{
    int i;
    for (i = 0; i < 0x50; i++) {
        g_00a84500[i] = 0;
    }
    g_00a84640 = 0;
    fn_46d170(&g_00a84640);
}
