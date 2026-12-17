/*
 * probes/r_46c1c0/READABLE.c -- Clean C reconstruction of 0x0046c1c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c1c0..0x0046c200 (51 B code + 13 B nop pad = 64 B span, TU 28).
 * - Semantics: Guard-checks g_00a86740 and g_0079eed4; returns 0 if either is zero.
 *   Otherwise clears g_0079eed4, loads args from g_0079eed0 (ecx) and g_0079eecc (edx),
 *   and tail-calls fn_46bfc0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a86740;
extern int g_0079eecc;
extern int g_0079eed0;
extern int g_0079eed4;
extern int __fastcall fn_46bfc0(int ecx, int edx);

int __fastcall t_46c1c0(void)
{
    if (g_00a86740 == 0)
        return 0;
    if (g_0079eed4 == 0)
        return 0;

    {
        int edx = g_0079eecc;
        int ecx = g_0079eed0;
        g_0079eed4 = 0;
        return fn_46bfc0(ecx, edx);
    }
}
