/*
 * probes/r_46c7c0/READABLE.c -- Clean C reconstruction of 0x0046c7c0 (63 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c7c0..0x0046c800 (TU 28, GAME).
 * - Semantics: Initializes DirectInput. Calls fn_47d038(hinst, 0x500, &g_007a01e0, 0).
 *   On failure, reports "DirectInputCreate" via fn_46d2b0 and returns 0.
 *   On success, calls vtable method at offset 0x10 (EnumDevices) on g_007a01e0 with
 *   (this, 4, fn_46c800, 0, 1) and returns g_007a0150.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct IDirectInputA_vtbl {
    void *QueryInterface;
    void *AddRef;
    void *Release;
    void *CreateDevice;
    int (__stdcall *EnumDevices)(void *this_, unsigned int dwDevType, void *lpCallback, void *pvRef, unsigned int dwFlags);
} IDirectInputA_vtbl;

typedef struct IDirectInputA {
    IDirectInputA_vtbl *lpVtbl;
} IDirectInputA;

extern IDirectInputA *g_007a01e0;
extern int g_007a0150;
extern const char g_004b8450[];

extern int __stdcall fn_47d038(void *hinst, unsigned int version, IDirectInputA **ppDI, void *punkOuter);
extern void __fastcall fn_46d2b0(const char *name);
extern void fn_46c800(void);

int __fastcall t_46c7c0(int unused, void *hinst)
{
    if (fn_47d038(hinst, 0x500, &g_007a01e0, 0) < 0) {
        fn_46d2b0(g_004b8450);
        return 0;
    }

    g_007a01e0->lpVtbl->EnumDevices(g_007a01e0, 4, fn_46c800, 0, 1);
    return g_007a0150;
}
