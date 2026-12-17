/*
 * probes/r_4701d0/READABLE.c -- Clean C reconstruction of 0x004701d0 (24 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004701d0..0x004701f0 (TU 30).
 * - Semantics: Calls fn_47e0b0(g_004b8bb4, 0, 0xFFFF) and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void *g_004b8bb4;
extern int __stdcall fn_47e0b0(void *a, int b, int c);

int __cdecl t_4701d0(void)
{
    fn_47e0b0(g_004b8bb4, 0, 0xFFFF);
    return 1;
}
