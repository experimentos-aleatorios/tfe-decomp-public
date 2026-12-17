/*
 * probes/r_45cfb0/READABLE.c -- Clean C reconstruction of 0x0045cfb0 (45 B + 3 B nop = 48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045cfb0..0x0045cfe0 (TU 27, 45 B code / 48 B span).
 * - Semantics: If g_00546b30 is set, calls fn_46c1c0() and clears it.
 *   Then calls fn_474ad0(). If function pointer g_00546b24 is set, calls it.
 *   Finally tail-calls fn_45e8b0().
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00546b30;
extern void (__fastcall *g_00546b24)(void);

extern void __fastcall fn_46c1c0(void);
extern void __fastcall fn_474ad0(void);
extern void __fastcall fn_45e8b0(void);

void __fastcall t_45cfb0(void)
{
    if (g_00546b30) {
        fn_46c1c0();
        g_00546b30 = 0;
    }
    fn_474ad0();
    if (g_00546b24) {
        g_00546b24();
    }
    fn_45e8b0();
}
