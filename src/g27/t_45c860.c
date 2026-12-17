/*
 * probes/r_45c860/READABLE.c -- Clean C reconstruction of 0x0045c860 (27 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c860..0x0045c87b (TU 27).
 * - Semantics: Lazy one-time initialization guard. If global g_00a866d8 is 0,
 *   calls fn_45c880(&g_00a86160, 0) to initialize it, then returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 27/27 B code (32 B span incl. padding), 0 differing bytes,
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a866d8;
extern unsigned char g_00a86160;
extern void __fastcall fn_45c880(void *p, int arg);

int __fastcall t_45c860(void)
{
    if (g_00a866d8 == 0) {
        fn_45c880(&g_00a86160, 0);
    }
    return 1;
}
