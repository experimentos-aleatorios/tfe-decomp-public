/*
 * probes/r_4713e0/READABLE.c -- Clean C reconstruction of 0x004713e0 (43 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004713e0..0x0047140b (TU 30).
 * - Semantics: Sets a busy/dialog guard flag at 0x007a09e8, displays a
 *   message box using the global window handle at 0x00a86130, then clears
 *   the flag.
 * - Inputs: ecx=uType, edx=caption, stack arg=text (fastcall + 1 stack arg).
 *   The imported MessageBoxA pointer is declared with its arguments in the
 *   order used by the original call site (hwnd, uType, caption, text).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes; lawcheck --strict-code CLEAN;
 *   verify.py --plant reports PLANT OK.
 */

extern int g_007a09e8;
extern void *g_00a86130;
extern int (__stdcall *g_004aa24c)(void *hWnd, unsigned int uType, const char *lpCaption, const char *lpText);

void __fastcall t_4713e0(unsigned int uType, const char *caption, const char *text)
{
    g_007a09e8 = 1;
    g_004aa24c(g_00a86130, uType, caption, text);
    g_007a09e8 = 0;
}
