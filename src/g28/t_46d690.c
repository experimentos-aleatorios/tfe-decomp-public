/*
 * probes/r_46d690/READABLE.c -- Clean C reconstruction of 0x0046d690 (31 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d690..0x0046d6af (TU 28).
 * - Semantics: If g_00a84234 is null, call fn_45c4a0(g_00a83cfc).
 *   Then tail-call fn_45d840(g_00a84488).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a84234;
extern void *g_00a83cfc;
extern void *g_00a84488;

extern void __fastcall fn_45c4a0(void *arg);
extern void __fastcall fn_45d840(void *arg);

void __fastcall t_46d690(void)
{
    if (g_00a84234 == 0) {
        fn_45c4a0(g_00a83cfc);
    }
    fn_45d840(g_00a84488);
}
