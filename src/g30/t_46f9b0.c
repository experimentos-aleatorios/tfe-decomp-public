/*
 * probes/r_46f9b0/READABLE.c -- Clean C reconstruction of 0x0046f9b0 (31 B + 1 B nop = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f9b0..0x0046f9d0 (TU 30).
 * - Semantics: Calls USER32!EnumWindows with callback fn_46f930 and a pointer to
 *   a local int initialized to 0, then returns that int.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef int (__stdcall *WNDENUMPROC)(void *hwnd, long lParam);

extern int (__stdcall *g_004aa230)(WNDENUMPROC lpEnumFunc, long lParam);
extern int __stdcall fn_46f930(void *hwnd, long lParam);

int __fastcall t_46f9b0(void)
{
    int result;
    result = 0;
    g_004aa230(fn_46f930, (long)&result);
    return result;
}
