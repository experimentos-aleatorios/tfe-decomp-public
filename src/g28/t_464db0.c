/*
 * probes/r_464db0/cand.c -- Clean C reconstruction of 0x00464db0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464db0..0x00464f30 (TU 28, 385 B code / 400 B span).
 * - Semantics: Initializes DirectDraw/Direct3D for a given GUID.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <string.h>
#pragma intrinsic(memset)

typedef struct DDCaps {
    unsigned int dwSize;
    unsigned int dwCaps;
    unsigned int dwCaps2;
    unsigned int dwCaps3;
    unsigned int dwCaps4;
    unsigned int dwReserved[86];
} DDCaps;

typedef struct Guid16 {
    int part[4];
} Guid16;

typedef struct IDDraw IDDraw;
typedef struct ID3D2 ID3D2;

typedef struct DDrawVtbl {
    int (__stdcall *QueryInterface)(IDDraw *self, const void *riid, void **ppv);
    unsigned long (__stdcall *AddRef)(IDDraw *self);
    unsigned long (__stdcall *Release)(IDDraw *self);
    void *slot3[8];
    int (__stdcall *GetCaps)(IDDraw *self, DDCaps *driverCaps, DDCaps *helCaps);
} DDrawVtbl;

struct IDDraw {
    const DDrawVtbl *lpVtbl;
};

typedef struct D3D2Vtbl {
    int (__stdcall *QueryInterface)(ID3D2 *self, const void *riid, void **ppv);
    unsigned long (__stdcall *AddRef)(ID3D2 *self);
    unsigned long (__stdcall *Release)(ID3D2 *self);
    int (__stdcall *EnumDevices)(ID3D2 *self, void *callback, void *context);
} D3D2Vtbl;

struct ID3D2 {
    const D3D2Vtbl *lpVtbl;
};

extern const void *g_005ea760;
extern IDDraw *g_005ea75c;
extern ID3D2 *g_005ea764;
extern Guid16 g_005f15e8;
extern IDDraw **g_00a866d8;

extern const char g_004b7880[];
extern const char g_004b789c[];
extern const char g_004b78b4[];
extern const unsigned char g_004aa590[];

extern int __cdecl fn_45b2b0(int a1, int a2, int a3, int a4);
extern void __fastcall fn_464770(const char *a, const char *b);
extern int __stdcall fn_479c40(int a1, int a2, int a3);
extern const char *__fastcall fn_4794e0(int hr);
extern int __stdcall fn_464790(const void *lpGuid, void *lpDeviceDesc, void *lpContext);

int __stdcall t_464db0(const Guid16 *lpGuid, int a2, int a3, void *lpContext)
{
    DDCaps drvCaps;
    DDCaps helCaps;
    unsigned int capSize;
    int hr;

    g_005ea760 = lpGuid;
    if (lpGuid != 0) {
        g_005f15e8 = *lpGuid;
    }

    g_005ea75c = 0;
    if (lpGuid == 0) {
        g_005ea75c = *g_00a866d8;
    } else {
        hr = fn_479c40((int)lpGuid, (int)&g_005ea75c, 0);
        if (hr != 0) {
            fn_45b2b0(0, (int)g_004b789c, (int)g_004b78b4, (int)fn_4794e0(hr));
        }
    }

    capSize = 0x16c;
    memset(&drvCaps, 0, sizeof(drvCaps));
    drvCaps.dwSize = capSize;
    memset(&helCaps, 0, sizeof(helCaps));
    helCaps.dwSize = capSize;

    if (g_005ea75c->lpVtbl->GetCaps(g_005ea75c, &drvCaps, &helCaps) != 0) {
        if (lpGuid != 0) {
            g_005ea75c->lpVtbl->Release(g_005ea75c);
        }
        return 1;
    }
    if ((drvCaps.dwCaps & 0x02000000) != 0 || (drvCaps.dwCaps & 0x00000001) == 0) {
        goto fail;
    }
    if (g_005ea75c->lpVtbl->QueryInterface(g_005ea75c, g_004aa590,
                                           (void **)&g_005ea764) != 0) {
        goto fail;
    }

    hr = g_005ea764->lpVtbl->EnumDevices(g_005ea764, (void *)fn_464790, lpContext);
    if (hr != 0) {
        fn_464770(g_004b7880, (const char *)hr);
        return 0;
    }

    g_005ea764->lpVtbl->Release(g_005ea764);
    if (lpGuid != 0) {
        g_005ea75c->lpVtbl->Release(g_005ea75c);
    }
    return 1;

fail:
    if (lpGuid != 0) {
        g_005ea75c->lpVtbl->Release(g_005ea75c);
    }
    return 1;
}
