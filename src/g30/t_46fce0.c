/*
 * probes/r_46fce0/READABLE.c -- Clean C reconstruction of 0x0046fce0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046fce0 (TU 30, GAME); 197 B code / 208 B span.
 * - Semantics: Initializes rendering/window state based on g_007a0850 (active
 *   flag) and g_007a0854 (mode). Returns 0 if inactive or for unknown modes.
 *   Mode 2 first calls ShowWindow(hwnd, SW_SHOW); mode 1 goes directly to the
 *   common setup: configure viewport/render state via a series of engine calls,
 *   optionally call fn_46fdb0() when g_00546ad4 is nonzero, clear g_007a0850,
 *   and return 1.
 * - Globals: g_007a0850 (active flag), g_007a0854 (mode), g_007a0560 (data),
 *   g_007a0698, g_00a86130 (HWND/window handle), g_007a0844, g_00546ad4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 208/208 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant => PLANT OK.
 */

typedef void *HWND;

extern int g_007a0850;
extern int g_007a0854;
extern char g_007a0560[];
extern int g_007a0698;
extern HWND g_00a86130;
extern int g_007a0844;
extern int g_00546ad4;

__declspec(dllimport) int __stdcall ShowWindow(HWND hWnd, int nCmdShow);

extern void __stdcall fn_47e370(void *p);
extern void __stdcall fn_47e190(int a, int b, int c, int d, int e, int f, int g);
extern void __fastcall fn_47ea90(int a);
extern void __stdcall fn_47e330(int a);
extern void __stdcall fn_47e310(int a);
extern void __stdcall fn_47e2f0(int a);
extern void __stdcall fn_47e2d0(int a);
extern void __stdcall fn_47e2b0(int a);
extern void __stdcall fn_47e290(int a, int b);
extern void __stdcall fn_47e270(int a, int b, int c);
extern void __stdcall fn_47e250(int a, int b, int c);
extern void __fastcall fn_46fdb0(void);
extern void __stdcall fn_47e1d0(int a);

int __fastcall t_46fce0(void)
{
    int mode;

    if (g_007a0850 == 0)
        return 0;

    mode = g_007a0854;
    switch (mode) {
    case 1:
        break;
    case 2:
        ShowWindow(g_00a86130, 9);
        break;
    default:
        return 0;
    }

    fn_47e370(g_007a0560);
    fn_47e190(g_00a86130, g_007a0698, 0, 0, 0, 2, 1);
    fn_47ea90(g_007a0844);
    fn_47e330(0);
    fn_47e310(7);
    fn_47e2f0(0);
    fn_47e2d0(6);
    fn_47e2b0(3);
    fn_47e290(0, 1);
    fn_47e270(0, 0, 0);
    fn_47e250(0, 1, 1);

    if (g_00546ad4 != 0) {
        fn_46fdb0();
        fn_47e1d0(2);
    } else {
        fn_47e1d0(0);
    }

    g_007a0850 = 0;
    return 1;
}
