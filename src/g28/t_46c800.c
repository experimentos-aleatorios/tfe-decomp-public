/*
 * PORT NOTES:
 * - Target: PC.EXE @ 0x0046c800 (579 B code / 592 B span, GAME TU 28)
 * - Calling convention: int __stdcall t_46c800(void *lpddi, void *pvRef)
 *   (DirectInput EnumDevices callback).
 * - Uses lpddi stack slot coalesced for dev (IDirectInputDeviceA*) after reading
 *   (char *)lpddi + 4 (guidInstance), matching MSVC 5.0 /O2's 0x5c-byte frame
 *   (DIPropDword 0x14 B + DIPropRange 0x18 B + DIDevCaps 0x2c B + dev2 4 B).
 * - Assigning QueryInterface/Acquire/GetCapabilities results to `long hr` before
 *   `if (hr != 0)` emits `cmp %esi, %eax` (using %esi=0) instead of `test %eax, %eax`.
 * - Verified: screen.py PASS (differing=0), lawcheck CLEAN, verify.py PLANT OK.
 */

typedef struct IUnknownObjVtbl {
    int (__stdcall *QueryInterface)(void *self, const void *riid, void **ppv);
    unsigned int (__stdcall *AddRef)(void *self);
    unsigned int (__stdcall *Release)(void *self);
    int (__stdcall *GetCapabilities)(void *self, void *caps);
    int (__stdcall *m10)(void *self);
    int (__stdcall *GetProperty)(void *self, const void *rguidProp, void *pdiph);
    int (__stdcall *SetProperty)(void *self, const void *rguidProp, void *pdiph);
    int (__stdcall *Acquire)(void *self);
    int (__stdcall *m20)(void *self);
    int (__stdcall *m24)(void *self);
    int (__stdcall *m28)(void *self);
    int (__stdcall *SetDataFormat)(void *self, const void *lpdf);
    int (__stdcall *m30)(void *self);
    int (__stdcall *SetCooperativeLevel)(void *self, void *hwnd, unsigned int dwFlags);
} IUnknownObjVtbl;

typedef struct IDirectInputVtbl {
    int (__stdcall *QueryInterface)(void *self, const void *riid, void **ppv);
    unsigned int (__stdcall *AddRef)(void *self);
    unsigned int (__stdcall *Release)(void *self);
    int (__stdcall *CreateDevice)(void *self, const void *rguid, void *lplpDev, void *pUnkOuter);
} IDirectInputVtbl;

typedef struct IDirectInputObj {
    IDirectInputVtbl *vtbl;
} IDirectInputObj;

typedef struct IUnknownObj {
    IUnknownObjVtbl *vtbl;
} IUnknownObj;

typedef struct DIPropRange {
    unsigned int dwSize;
    unsigned int dwHeaderSize;
    unsigned int dwObj;
    unsigned int dwHow;
    int lMin;
    int lMax;
} DIPropRange;

typedef struct DIPropDword {
    unsigned int dwSize;
    unsigned int dwHeaderSize;
    unsigned int dwObj;
    unsigned int dwHow;
    unsigned int dwData;
} DIPropDword;

typedef struct DIDevCaps {
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwDevType;
    unsigned int dwAxes;
    unsigned int dwButtons;
    unsigned int dwPOVs;
    unsigned int dwFFSamplePeriod;
    unsigned int dwFFMinTimeResolution;
    unsigned int dwFirmwareRevision;
    unsigned int dwHardwareRevision;
    unsigned int dwFFDriverVersion;
} DIDevCaps;

extern IUnknownObj *g_0079f010[];
extern int g_007a0150;
extern int g_007a0158[16];
extern int g_007a01a0[16];
extern IDirectInputObj *g_007a01e0;
extern void *g_00a86130;
extern unsigned char g_0047da80[];
extern unsigned char g_004aa5d8[];

int __stdcall t_46c800(void *lpddi, void *pvRef) {
    IUnknownObj *dev;
    IUnknownObj *dev2;
    DIPropDword prop;
    DIPropRange range;
    DIDevCaps caps;
    long hr;

    if (g_007a0150 > 16) {
        return 0;
    }

    if (g_007a01e0->vtbl->CreateDevice(g_007a01e0, (char *)lpddi + 4, (void *)&dev, 0) != 0) {
        return 1;
    }

    if (dev->vtbl->SetDataFormat(dev, g_0047da80) != 0) {
        dev->vtbl->Release(dev);
        return 1;
    }

    if (dev->vtbl->SetCooperativeLevel(dev, g_00a86130, 9) != 0) {
        dev->vtbl->Release(dev);
        return 1;
    }

    range.dwSize = 0x18;
    range.dwHeaderSize = 0x10;
    range.dwObj = 0;
    range.dwHow = 1;
    range.lMin = -1000;
    range.lMax = 1000;
    if (dev->vtbl->SetProperty(dev, (void *)4, &range) != 0) {
        dev->vtbl->Release(dev);
        return 1;
    }

    range.dwObj = 4;
    if (dev->vtbl->SetProperty(dev, (void *)4, &range) != 0) {
        dev->vtbl->Release(dev);
        return 1;
    }

    range.dwObj = 8;
    if (dev->vtbl->GetProperty(dev, (void *)4, &range) == 0) {
        g_007a01a0[g_007a0150] = range.lMax;
    } else {
        g_007a01a0[g_007a0150] = 0;
    }

    prop.dwSize = 0x14;
    prop.dwHeaderSize = 0x10;
    prop.dwObj = 0;
    prop.dwHow = 0;
    prop.dwData = 0;
    dev->vtbl->SetProperty(dev, (void *)9, &prop);

    hr = dev->vtbl->QueryInterface(dev, g_004aa5d8, (void **)&dev2);
    if (hr != 0) {
        dev->vtbl->Release(dev);
        return 1;
    }

    hr = dev->vtbl->Acquire(dev);
    if (hr != 0) {
        dev->vtbl->Release(dev);
        return 1;
    }

    caps.dwSize = 0x2c;
    hr = dev2->vtbl->GetCapabilities(dev2, &caps);
    if (hr != 0) {
        dev->vtbl->Release(dev);
        return 1;
    }

    if ((caps.dwFlags & 0x100) != 0) {
        g_007a0158[g_007a0150] = 1;
    }

    dev->vtbl->Release(dev);
    g_0079f010[g_007a0150] = dev2;
    g_007a0150++;
    return 1;
}
