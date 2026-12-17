/*
 * probes/r_46c260/READABLE.c -- Clean C reconstruction of 0x0046c260 (332 B code / 336 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c260..0x0046c3b0 (TU 28, GAME region).
 * - Semantics: Initializes DirectInput keyboard device. Calls DirectInputCreateA
 *   (fn_47d038), creates device by GUID at g_004aa5c8, sets data format
 *   (g_0047d020), sets cooperative level (g_00a86130, flags 0x0A), acquires
 *   device, and clears g_0079f000 on success. Logs errors via fn_45b2b0/fn_45b3c0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 336/336 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct DIDeviceVtbl {
    int (__stdcall *QueryInterface)(void *self, const void *riid, void **ppv);
    unsigned long (__stdcall *AddRef)(void *self);
    unsigned long (__stdcall *Release)(void *self);
    int (__stdcall *GetCapabilities)(void *self, void *caps);
    int (__stdcall *EnumObjects)(void *self, void *cb, void *ref, unsigned long flags);
    int (__stdcall *GetProperty)(void *self, const void *rguid, void *pdiph);
    int (__stdcall *SetProperty)(void *self, const void *rguid, const void *pdiph);
    int (__stdcall *Acquire)(void *self);
    int (__stdcall *Unacquire)(void *self);
    int (__stdcall *GetDeviceState)(void *self, unsigned long cbData, void *lpvData);
    int (__stdcall *GetDeviceData)(void *self, unsigned long cbObjectData, void *rgdod, unsigned long *pdwInOut, unsigned long dwFlags);
    int (__stdcall *SetDataFormat)(void *self, const void *lpdf);
    int (__stdcall *SetEventNotification)(void *self, void *hEvent);
    int (__stdcall *SetCooperativeLevel)(void *self, void *hwnd, unsigned long dwFlags);
    int (__stdcall *GetObjectInfo)(void *self, void *pdidoi, unsigned long dwObj, unsigned long dwHow);
    int (__stdcall *GetDeviceInfo)(void *self, void *pdidi);
    int (__stdcall *RunControlPanel)(void *self, void *hwndOwner, unsigned long dwFlags);
    int (__stdcall *Initialize)(void *self, void *hinst, unsigned long dwVersion, const void *rguid);
} DIDeviceVtbl;

typedef struct DIObject {
    DIDeviceVtbl *lpVtbl;
} DIObject;

typedef struct DICreateVtbl {
    int (__stdcall *QueryInterface)(void *self, const void *riid, void **ppv);
    unsigned long (__stdcall *AddRef)(void *self);
    unsigned long (__stdcall *Release)(void *self);
    int (__stdcall *CreateDevice)(void *self, const void *rguid, DIObject **lplpDirectInputDevice, void *pUnkOuter);
} DICreateVtbl;

typedef struct DIInput {
    DICreateVtbl *lpVtbl;
} DIInput;

typedef struct GUID4 {
    unsigned long Data1;
    unsigned long Data2;
    unsigned long Data3;
    unsigned long Data4;
} GUID4;

extern DIInput *g_0079f008;
extern DIObject *g_0079f00c;
extern short g_0079f000;
extern GUID4 g_004aa5c8;
extern void *g_00a86128;
extern void *g_00a86130;
extern const char g_0047d020[];

extern const char g_004b8288[];
extern const char g_004b82ac[];
extern const char g_004b82c8[];
extern const char g_004b82f4[];
extern const char g_004b830c[];
extern const char g_004b8320[];
extern const char g_004b8344[];
extern const char g_004b8368[];

extern int __stdcall fn_47d038(void *hinst, unsigned long dwVersion, DIInput **ppDI, void *punkOuter);
extern void __cdecl fn_45b2b0(int, const char *, ...);
extern void __cdecl fn_45b3c0(const char *, ...);

void __fastcall t_46c260(void)
{
    GUID4 guid;
    int hr;
    DIInput *di;
    DIObject *dev;

    guid = g_004aa5c8;

    hr = fn_47d038(g_00a86128, 0x500, &g_0079f008, 0);
    if (hr != 0) {
        if (hr == (int)0x8007047e) {
            fn_45b2b0(0, g_004b8368);
        } else {
            fn_45b2b0(0, g_004b8288, hr);
            return;
        }
    }

    di = g_0079f008;
    hr = di->lpVtbl->CreateDevice(di, &guid, &g_0079f00c, 0);
    if (hr != 0) {
        fn_45b2b0(0, g_004b8344, hr);
        return;
    }

    dev = g_0079f00c;
    hr = dev->lpVtbl->SetDataFormat(dev, g_0047d020);
    if (hr != 0) {
        fn_45b2b0(0, g_004b8320, hr);
        return;
    }

    dev = g_0079f00c;
    hr = dev->lpVtbl->SetCooperativeLevel(dev, g_00a86130, 10);
    if (hr != 0) {
        if (hr != (int)0x80070015) {
            if (hr == (int)0x80070057) {
                fn_45b3c0(g_004b830c);
            }
        } else {
            fn_45b3c0(g_004b82f4);
        }
        fn_45b2b0(0, g_004b82c8, hr);
        return;
    }

    dev = g_0079f00c;
    hr = dev->lpVtbl->Acquire(dev);
    if (hr != 0) {
        fn_45b3c0(g_004b82ac, hr);
    }

    g_0079f000 = 0;
}
