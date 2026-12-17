/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046ca50..0x0046ca9f (69 B code / 80 B span, TU 28, GAME).
 * - Semantics: Polls up to 16 DirectInput joystick devices (g_0079f010[]) and
 *   reads each 0x110-byte DIJOYSTATE2 into g_0079f050[]. Note that PC.EXE
 *   contains the classic swapped-argument memset(dst, sizeof(*dst), 0) bug,
 *   emitting dead eax=0x110 / ecx=0 setup immediately before Poll().
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <string.h>

typedef struct IDirectInputDevice2Vtbl {
    void *pad0[9];
    int (__stdcall *GetDeviceState)(void *self, unsigned int cbData, void *lpvData);
    void *pad1[15];
    int (__stdcall *Poll)(void *self);
} IDirectInputDevice2Vtbl;

typedef struct IDirectInputDevice2 {
    IDirectInputDevice2Vtbl *lpVtbl;
} IDirectInputDevice2;

typedef struct DIJoyState2 {
    char data[0x110];
} DIJoyState2;

extern IDirectInputDevice2 *g_0079f010[16];
extern DIJoyState2 g_0079f050[16];

void __fastcall t_46ca50(void)
{
    int i;
    for (i = 0; i < 16; i++) {
        if (g_0079f010[i]) {
            memset(&g_0079f050[i], sizeof(DIJoyState2), 0);
            if (g_0079f010[i]->lpVtbl->Poll(g_0079f010[i]) == 0) {
                g_0079f010[i]->lpVtbl->GetDeviceState(
                    g_0079f010[i], sizeof(DIJoyState2), &g_0079f050[i]);
            }
        }
    }
}
