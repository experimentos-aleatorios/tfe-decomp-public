/*
 * probes/r_45cfe0/READABLE.c -- Clean C reconstruction of 0x0045cfe0 (50 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045cfe0..0x0045d012 (TU 27, GAME).
 * - Semantics: Calls fn_474ab0, invokes optional callback at g_00546b20,
 *   then if both g_00a86740 and g_0079eed8 are non-null sets g_00546b30 = 1
 *   and tail-calls fn_46c170; otherwise returns.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 50 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_474ab0(void);
extern void __fastcall fn_46c170(void);
extern void (__fastcall *g_00546b20)(void);
extern int g_00a86740;
extern int g_0079eed8;
extern int g_00546b30;

void __fastcall t_45cfe0(void)
{
    fn_474ab0();
    if (g_00546b20) {
        g_00546b20();
    }
    if (g_00a86740 && g_0079eed8) {
        g_00546b30 = 1;
        fn_46c170();
    }
}
