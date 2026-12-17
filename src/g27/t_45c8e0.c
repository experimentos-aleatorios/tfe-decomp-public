/*
 * probes/r_45c8e0/READABLE.c -- Clean C reconstruction of 0x0045c8e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c8e0..0x0045c900 (21 B code + 11 B nop padding = 32 B span)
 * - Semantics: Calls fn_45c900 with global object at 0x00a86160, then calls
 *   fn_458300, and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_45c900(void *p);
extern void __fastcall fn_458300(void);
extern char g_00a86160[];

int __fastcall t_45c8e0(void)
{
    fn_45c900(g_00a86160);
    fn_458300();
    return 1;
}
