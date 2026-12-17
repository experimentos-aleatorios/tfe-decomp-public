/*
 * probes/r_472410/READABLE.c -- Clean C reconstruction of 0x00472410 (64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472410..0x00472450 (TU 31, GAME).
 * - Semantics: Destructor/cleanup-style routine. Calls fn_474f30(self),
 *   ReleaseDC(g_00a86130, g_00a8612c) via IAT g_004aa1c0, destroys
 *   accelerator table g_00546b0c via IAT g_004aa234 if non-null, clears it,
 *   then calls fn_49c990(self).
 * - Globals: g_00a8612c (HDC-as-int), g_00a86130 (HWND), g_00546b0c (HACCEL).
 * - IAT imports: g_004aa1c0 = USER32!ReleaseDC, g_004aa234 = USER32!DestroyAcceleratorTable.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef void *HWND;
typedef void *HDC;
typedef void *HACCEL;

extern int g_00a8612c;
extern HWND g_00a86130;
extern HACCEL g_00546b0c;

extern void __fastcall fn_474f30(void *self);
extern int (__stdcall *g_004aa1c0)(HWND hWnd, HDC hDC); /* USER32!ReleaseDC */
extern int (__stdcall *g_004aa234)(HACCEL hAccel); /* USER32!DestroyAcceleratorTable */
extern void __cdecl fn_49c990(void *self);

void __fastcall t_472410(void *self)
{
    fn_474f30(self);
    g_004aa1c0(g_00a86130, (HDC)g_00a8612c);
    if (g_00546b0c != 0) {
        g_004aa234(g_00546b0c);
    }
    g_00546b0c = 0;
    fn_49c990(self);
}
