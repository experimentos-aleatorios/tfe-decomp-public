/*
 * probes/r_46c6b0/READABLE.c -- Clean C reconstruction of 0x0046c6b0 (44 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c6b0..0x0046c6e0 (TU 28, GAME).
 * - Semantics: If g_00a89300 is set, loads g_00a86160; if nonzero, calls fn_45e7e0
 *   with that value in ECX (__fastcall), then reports fatal error 8 with string
 *   "No UpdateEvent during a LockBmap" via fn_45b2b0. Always tail-calls fn_45d400.
 * - fn_45e7e0 takes an int parameter to match the observed `mov ecx,[g_00a86160]`
 *   register setup in the original; the value is the loaded guard/global value.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a89300;
extern int g_00a86160;
extern const char g_004b842c[];

extern void __fastcall fn_45e7e0(int);
extern void __cdecl fn_45b2b0(int, const char *);
extern void __fastcall fn_45d400(void);

void __fastcall t_46c6b0(void)
{
    if (g_00a89300) {
        int v = g_00a86160;
        if (v)
            fn_45e7e0(v);
        fn_45b2b0(8, g_004b842c);
    }
    fn_45d400();
}
