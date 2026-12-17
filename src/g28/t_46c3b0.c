/*
 * probes/r_46c3b0/READABLE.c -- Clean C reconstruction of 0x0046c3b0 (563 B code / 576 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c3b0..0x0046c5f0 (TU 28, GAME).
 * - Semantics: Two routines packed in one 576-byte span:
 *   1) t_46c3b0 (0x0046c3b0..0x0046c5ca): Calls USER32!GetKeyboardState(g_0079ef00),
 *      polls DirectInput device g_0079f00c->GetDeviceState(256, state) in a retry loop
 *      handling DIERR_NOTACQUIRED / E_PENDING / DIERR_INPUTLOST (Acquire) / DIERR_INVALIDPARAM /
 *      DI_OK, and maps numpad and modifier DirectInput scan codes into virtual-key slots in
 *      g_0079ef00 (combining L/R Ctrl into VK_CONTROL and L/R Alt into VK_MENU).
 *   2) t_46c5d0 (0x0046c5d0..0x0046c5e3): Unreferenced/packed helper in the same span that
 *      drains fn_4582c0() while it returns non-zero.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/O2 without /Gy so both functions share one .text
 *   section) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * - Verification: 576/576 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct DIDeviceVtbl {
    unsigned char pad0[0x1c];
    int (__stdcall *Acquire)(void *self);
    unsigned char pad20[0x4];
    int (__stdcall *GetDeviceState)(void *self, unsigned int cbData, void *lpvData);
} DIDeviceVtbl;

typedef struct DIObject {
    DIDeviceVtbl *lpVtbl;
} DIObject;

extern const char g_004b830c[];
extern const char g_004b83c4[];
extern const char g_004b83e8[];
extern const char g_004b840c[];
extern const char g_004b8420[];
extern unsigned char g_0079ef00[];
extern DIObject *g_0079f00c;

extern int (__stdcall *g_004aa224)(unsigned char *lpKeyState);

extern int __fastcall fn_4582c0(void);
extern int __cdecl fn_45b2b0(int a1, const char *fmt, ...);
extern void __cdecl fn_45b3c0(const char *fmt, ...);

void __fastcall t_46c3b0(void)
{
    unsigned char state[256];
    int hr;

    g_004aa224(g_0079ef00);
    if (g_0079f00c == 0) {
        return;
    }

    for (;;) {
        hr = g_0079f00c->lpVtbl->GetDeviceState(g_0079f00c, 0x100, state);
        switch (hr) {
        case (int)0x8007000c:
            fn_45b3c0(g_004b840c);
            continue;
        case (int)0x8000000a:
            fn_45b3c0(g_004b8420);
            continue;
        case (int)0x8007001e:
            hr = g_0079f00c->lpVtbl->Acquire(g_0079f00c);
            if (hr != 0) {
                fn_45b3c0(g_004b83c4, hr);
                return;
            }
            continue;
        case (int)0x80070057:
            fn_45b3c0(g_004b830c);
            continue;
        case 0:
            break;
        default:
            fn_45b2b0(0, g_004b83e8, hr);
            return;
        }
        break;
    }

    g_0079ef00[0xa2] = 0;
    g_0079ef00[0xa0] = 0;
    g_0079ef00[0xa4] = 0;
    g_0079ef00[0xa3] = 0;
    g_0079ef00[0xa1] = 0;
    g_0079ef00[0xa5] = 0;
    g_0079ef00[0x60] = 0;

    if (state[0x52]) {
        g_0079ef00[0x60] = 0x80;
    }
    if (state[0x4f]) {
        g_0079ef00[0x61] = 0x80;
    }
    if (state[0x50]) {
        g_0079ef00[0x62] = 0x80;
    }
    if (state[0x50]) {
        g_0079ef00[0x63] = 0x80;
    }
    if (state[0x51]) {
        g_0079ef00[0x64] = 0x80;
    }
    if (state[0x4b]) {
        g_0079ef00[0x64] = 0x80;
    }
    if (state[0x4c]) {
        g_0079ef00[0x65] = 0x80;
    }
    if (state[0x4d]) {
        g_0079ef00[0x66] = 0x80;
    }
    if (state[0x47]) {
        g_0079ef00[0x67] = 0x80;
    }
    if (state[0x48]) {
        g_0079ef00[0x68] = 0x80;
    }
    if (state[0x49]) {
        g_0079ef00[0x69] = 0x80;
    }
    if (state[0x2a]) {
        g_0079ef00[0xa0] = 0x80;
    }
    if (state[0x38]) {
        g_0079ef00[0xa4] = 0x80;
    }
    if (state[0xb8]) {
        g_0079ef00[0xa5] = 0x80;
    }
    if (state[0x1d]) {
        g_0079ef00[0xa2] = 0x80;
    }
    if (state[0x9d]) {
        g_0079ef00[0xa3] = 0x80;
    }
    if (state[0x9d]) {
        g_0079ef00[0xa3] = 0x80;
    }

    g_0079ef00[0x10] = g_0079ef00[0xa0];
    g_0079ef00[0x11] = g_0079ef00[0xa2] | g_0079ef00[0xa3];
    g_0079ef00[0x12] = g_0079ef00[0xa4] | g_0079ef00[0xa5];
}

void __fastcall t_46c5d0(void)
{
    while (fn_4582c0()) {
    }
}
