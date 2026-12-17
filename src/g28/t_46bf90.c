/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046bf90..0x0046bfc0 (TU 28, 37 B code / 48 B span)
 * - Semantics: Calls KillTimer on global HWND g_00a86130 with timer ID
 *   0xFADA0, then forwards g_0079eed0/g_0079eecc to fn_46bfc0 via
 *   __fastcall (ecx=g_0079eed0, edx=g_0079eecc).
 * - Globals: g_00a86130 (HWND), g_0079eecc, g_0079eed0.
 * - Callees: USER32!KillTimer (IAT 0x004aa21c), fn_46bfc0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef int BOOL;
typedef unsigned int UINT_PTR;
typedef void *HWND;

extern HWND g_00a86130;
extern int g_0079eecc;
extern int g_0079eed0;

extern __declspec(dllimport) BOOL __stdcall KillTimer(HWND hWnd, UINT_PTR uIDEvent);
extern void __fastcall fn_46bfc0(int ecx_arg, int edx_arg);

void __stdcall t_46bf90(int a, int b, int c, int d)
{
    KillTimer(g_00a86130, 0xFADA0u);
    fn_46bfc0(g_0079eed0, g_0079eecc);
}
