/*
 * probes/r_474b00/READABLE.c
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00474b00..0x00474b1f (31 B code / 32 B span, TU 31).
 * - Semantics: initializes a local HWND/result slot to 0, calls EnumWindows
 *   (USER32 IAT at 0x004aa230) with callback fn_474b20 and &result as lParam,
 *   then returns the slot value written by the callback.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */
typedef int (__stdcall *WNDENUMPROC)(int hwnd, long lParam);

extern int (__stdcall *g_004aa230)(WNDENUMPROC lpEnumFunc, long lParam); /* USER32!EnumWindows */
extern int __stdcall fn_474b20(int hwnd, long lParam);

int __fastcall t_474b00(void)
{
    int result;
    result = 0;
    g_004aa230(fn_474b20, (long)&result);
    return result;
}
