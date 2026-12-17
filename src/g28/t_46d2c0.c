/*
 * probes/r_46d2c0/READABLE.c -- Clean C reconstruction of 0x0046d2c0 (54 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d2c0..0x0046d300 (TU 28).
 * - Semantics: If g_007a0328 is set, logs "in event movie (%x %x)" with (arg1, arg2)
 *   via fn_46d2b0; if arg1 is 8 or 1, clears g_007a032c. Returns 1.
 * - Globals: g_007a0328 (flag), g_007a032c (cleared on event 1/8).
 * - Callee: fn_46d2b0 (variadic printf-like logger).
 * - String: g_004b88f0 = "in event movie (%x %x)".
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_007a0328;
extern int g_007a032c;
extern const char g_004b88f0[];
extern void __cdecl fn_46d2b0(const char *fmt, ...);

int __fastcall t_46d2c0(int arg1, int arg2)
{
    if (g_007a0328 != 0) {
        fn_46d2b0(g_004b88f0, arg1, arg2);
        if (arg1 == 8 || arg1 == 1) {
            g_007a032c = 0;
        }
    }
    return 1;
}
