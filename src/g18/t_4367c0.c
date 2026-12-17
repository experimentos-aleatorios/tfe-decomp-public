/*
 * probes/r_4367c0/READABLE.c -- Clean C reconstruction of 0x004367c0 (83 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004367c0..0x00436820 (TU 18, GAME).
 * - Semantics: Passes the input parameter to fn_44e1b0, stores it as a short in
 *   g_00a371d4, sets g_00a371d6 = 0x12 and g_00a365a0 = 1. Tries fn_435d20 with
 *   the sign-extended short parameter; on success calls fn_435860 and returns 1.
 *   Otherwise tries fn_435db0; on success calls fn_435860 and returns 1. Returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 83 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern short g_00a371d4;
extern short g_00a371d6;
extern int   g_00a365a0;

extern void __fastcall fn_44e1b0(int param);
extern int  __fastcall fn_435d20(int param);
extern void __fastcall fn_435860(void);
extern int  __fastcall fn_435db0(void);

int __fastcall t_4367c0(int param)
{
    fn_44e1b0(param);
    g_00a371d4 = (short)param;
    g_00a371d6 = 0x12;
    g_00a365a0 = 1;

    if (fn_435d20((short)param)) {
        fn_435860();
        return 1;
    }
    if (fn_435db0()) {
        fn_435860();
        return 1;
    }
    return 0;
}
