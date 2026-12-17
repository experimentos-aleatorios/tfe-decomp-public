/*
 * probes/r_4637f0/READABLE.c -- Clean C reconstruction of 0x004637f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004637f0..0x00463804 (20 B code, 32 B span incl. padding)
 * - Semantics: If g_005e8edc == 1, calls fn_461620(); always returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_005e8edc;
extern void __fastcall fn_461620(void);

int __fastcall t_4637f0(void)
{
    if (g_005e8edc == 1) {
        fn_461620();
    }
    return 1;
}
