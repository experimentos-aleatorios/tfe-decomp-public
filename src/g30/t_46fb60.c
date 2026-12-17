/*
 * READABLE.c -- Reconstruction of 0x0046fb60 (t_46fb60)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046fb60 (35 B code / 48 B span, TU 30, GAME).
 * - Semantics: Lazy initialization guard. If global g_007a0840 is already
 *   nonzero, returns 1. Otherwise calls fn_47e470(); on success (nonzero)
 *   sets g_007a0840 = 1. Always returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

extern int g_007a0840;
extern int __fastcall fn_47e470(void);

int __fastcall t_46fb60(void)
{
    if (g_007a0840 == 0) {
        if (fn_47e470() != 0) {
            int v = 1;
            g_007a0840 = v;
            return v;
        }
    }
    return 1;
}
