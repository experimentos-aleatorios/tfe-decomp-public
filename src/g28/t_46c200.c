/*
 * probes/r_46c200/READABLE.c -- Clean C reconstruction of 0x0046c200
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c200..0x0046c240 (TU 28, 50 B code / 64 B span).
 * - Semantics: If CD audio handle/global at g_00a86740 is set, calls fn_46c120(),
 *   issues MCI "close cdaudio", clears g_0079eedc, and returns 1; otherwise returns 0.
 * - Globals: g_00a86740 (CD audio active flag/handle), g_0079eedc (cleared on close).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a86740;
extern int g_0079eedc;
extern const char g_004b8278[];

extern void __fastcall fn_46c120(void);
__declspec(dllimport) int __stdcall mciSendStringA(const char *lpstrCommand, char *lpstrReturnString, unsigned int uReturnLength, void *hwndCallback);

int __fastcall t_46c200(void)
{
    if (g_00a86740 == 0) {
        return 0;
    }

    fn_46c120();
    mciSendStringA(g_004b8278, (char *)0, 0, (void *)0);
    g_0079eedc = 0;
    return 1;
}
