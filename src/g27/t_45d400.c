/* PORT NOTES:
 * PC.EXE @ 0x0045d400 (t_45d400), __fastcall, void, 246B code / 256B span.
 * Reentrancy guard g_00546b18. If g_00546b00 set, calls fn_45b2b0(0x13, g_00546b00).
 * Pumps Win32 messages via PeekMessageA/TranslateAcceleratorA/TranslateMessage/
 * DispatchMessageA until queue empty. Post-drain: if g_00546b10 && !g_00546b14,
 * sets g_00546b14, calls fn_46d300, then g_00a86144() or fn_45c3a0()+fn_45c480(0).
 * If g_004b69cc == 0 Sleep(100) and re-pump; else fn_46c3b0() and clears guard.
 * MSVC 5.0 SP3 /Gr /O2. IAT calls declared __declspec(dllimport) __stdcall for hoisting.
 */

#include <windows.h>

extern int g_004b69cc;
extern int g_00546b00;
extern void *g_00546b0c;
extern int g_00546b10;
extern int g_00546b14;
extern int g_00546b18;
extern void *g_00a86130;
extern void (__cdecl *g_00a86144)(void);

extern int __cdecl fn_45b2b0(int a1, int a2);
extern int __fastcall fn_45c3a0(void);
extern void __fastcall fn_45c480(void *this_ptr);
extern void __fastcall fn_46c3b0(void);
extern void __fastcall fn_46d300(void);

void __fastcall t_45d400(void)
{
    MSG msg;
    int one;

    if (g_00546b18 != 0) {
        return;
    }

    one = 1;
    g_00546b18 = one;

    if (g_00546b00 != 0) {
        fn_45b2b0(0x13, g_00546b00);
    }

    do {
        while (PeekMessageA(&msg, (HWND)0, 0, 0, (UINT)one)) {
            if (TranslateAcceleratorA((HWND)g_00a86130, (HACCEL)g_00546b0c, &msg) == 0) {
                TranslateMessage(&msg);
            }
            DispatchMessageA(&msg);
        }

        if (g_00546b10 != 0) {
            if (g_00546b14 == 0) {
                g_00546b14 = one;
                fn_46d300();
                if (g_00a86144 != (void *)0) {
                    g_00a86144();
                } else {
                    fn_45c3a0();
                    fn_45c480((void *)0);
                }
            }
        }

        if (g_004b69cc != 0) {
            break;
        }
        Sleep(100);
    } while (1);

    fn_46c3b0();
    g_00546b18 = 0;
}
