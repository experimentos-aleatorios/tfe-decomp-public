/*
 * probes/r_46c640/READABLE.c -- Clean C reconstruction of 0x0046c640
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c640..0x0046c680 (56 B code / 64 B span, TU 28).
 * - Semantics: If g_0079f000 is zero, return 0. Otherwise save the low byte of
 *   the dword at g_0079eee0, call fn_49db50(g_0079eee0, g_0079eee0+2, 30),
 *   decrement g_0079f000, and return the saved byte.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned short g_0079f000;
extern unsigned char g_0079eee0[32];
extern void __cdecl fn_49db50(unsigned char *dst, unsigned char *src, int n);

int __fastcall t_46c640(void)
{
    unsigned int v;

    if (g_0079f000 == 0) {
        return 0;
    }

    v = *(unsigned int *)g_0079eee0;
    fn_49db50(g_0079eee0, g_0079eee0 + 2, 30);
    g_0079f000--;
    return (int)(v & 0xFF);
}
