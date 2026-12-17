/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x004651a0 (880 B span, TU 28, GAME).
 * DirectDraw / Direct3D 5 renderer initialization.
 * Pure readable C reconstruction for MSVC 5.0 SP3 (/O2).
 */
#include <stddef.h>
#include <string.h>
#include <windows.h>
#pragma intrinsic(memset)

typedef struct Vtbl Vtbl;
typedef struct Obj { Vtbl *vtbl; } Obj;

struct Vtbl {
    long (__stdcall *QueryInterface)(Obj *self, const void *riid, void **ppv);
    unsigned long (__stdcall *AddRef)(Obj *self);
    unsigned long (__stdcall *Release)(Obj *self);
    long (__stdcall *AddAttachedSurface)(Obj *self, Obj *surf);
    void *m10;
    void *m14;
    long (__stdcall *CreateSurface)(Obj *self, void *desc, Obj **surf, void *outer);
    void *m1c;
    long (__stdcall *CreateDevice)(Obj *self, void *caps, Obj *surface, Obj **device);
    void *m24;
    long (__stdcall *EnumTextureFormats)(Obj *self);
    long (__stdcall *BeginScene)(Obj *self);
    void *m30, *m34, *m38, *m3c, *m40, *m44, *m48, *m4c, *m50, *m54, *m58;
    long (__stdcall *SetRenderState)(Obj *self, unsigned long state, unsigned long value);
};

typedef struct Ctx578 { char pad0[4]; Obj *dd; } Ctx578;
typedef struct Ctx { char pad0[0x578]; Ctx578 *p578; } Ctx;
typedef struct Dev {
    int field_00;
    unsigned int w;
    unsigned int h;
    int field_0c;
    int field_10;
    Obj *surface;
} Dev;

typedef struct SurfDesc {
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwHeight;
    unsigned int dwWidth;
    unsigned int lPitch;
    unsigned int dwBackBufferCount;
    unsigned int dwRefreshRate;
    unsigned int dwAlphaBitDepth;
    unsigned int dwReserved;
    void *lpSurface;
    unsigned int ddckCKDestOverlay[2];
    unsigned int ddckCKDestBlt[2];
    unsigned int ddckCKSrcOverlay[2];
    unsigned int ddckCKSrcBlt[2];
    unsigned int ddpfPixelFormat[8];
    unsigned int ddsCaps;
} SurfDesc;

typedef struct Out {
    Ctx *ctx;
    char pad004[0x5b0];
    unsigned int w;
    unsigned int h;
    char pad5bc[0x14];
    void *devCaps;
    char pad5d4[0xc];
    Obj *dd;
    Obj *d3d2;
    Obj *device;
    int hasRgbTexture;
    char pad5f0[4];
    unsigned int field_5f4;
    char pad5f8[0x10];
    unsigned int field_608;
    char pad60c[4];
    unsigned int field_610;
    char pad614[0x64];
    unsigned int field_678;
    char pad67c[0x24];
    unsigned int field_6a0;
    unsigned int field_6a4;
    unsigned int field_6a8;
    char pad6ac[0x18];
    unsigned int field_6c4;
    char pad6c8[8];
    unsigned int field_6d0;
    char pad6d4[4];
    unsigned int field_6d8;
    unsigned int field_6dc;
    char pad6e0[4];
    Obj *zbuffer;
} Out;

extern const char g_004b789c[];
extern const char g_004b78c8[];
extern const char g_004b78e4[];
extern const char g_004b78fc[];
extern const char g_004b7914[];
extern const char g_004b7930[];
extern const char g_004aa590[];
int __cdecl fn_45b2b0(int a1, ...);
const char *__fastcall fn_4794e0(long hr);

int __fastcall t_4651a0(Ctx *ctx, Dev *dev, Out *out, Obj *zbuffer)
{
    Obj *surface;
    SurfDesc desc;
    Obj *zOut;
    unsigned int f678;
    long hr;

    surface = dev->surface;
    out->ctx = ctx;
    out->w = dev->w;
    out->h = dev->h;
    f678 = out->field_678;
    out->field_608 = 0;
    out->field_5f4 = 0;
    out->dd = ctx->p578->dd;
    if (f678 == 0)
        zbuffer = 0;
    zOut = 0;
    if (zbuffer != 0) {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = 0x47;
        desc.ddsCaps = 0x20800 + (out->field_610 ? 0x3800 : 0);
        desc.dwHeight = out->h;
        desc.dwWidth = out->w;
        desc.dwRefreshRate = f678;
        hr = out->dd->vtbl->CreateSurface(out->dd, &desc, &zOut, 0);
        if (hr == (long)0x8876017c) {
            zOut = 0;
            zbuffer = 0;
        } else {
            if (hr != 0)
                fn_45b2b0(0, (int)g_004b789c, (int)g_004b7930, (int)fn_4794e0(hr));
            hr = surface->vtbl->AddAttachedSurface(surface, zOut);
            if (hr != 0)
                fn_45b2b0(0, (int)g_004b789c, (int)g_004b7914, (int)fn_4794e0(hr));
        }
    }
    out->zbuffer = zOut;
    hr = out->dd->vtbl->QueryInterface(out->dd, g_004aa590, (void **)&out->d3d2);
    if (hr != 0)
        fn_45b2b0(0, (int)g_004b789c, (int)g_004b78fc, (int)fn_4794e0(hr));
    hr = out->d3d2->vtbl->CreateDevice(out->d3d2, &out->devCaps, surface, &out->device);
    if (hr != 0)
        fn_45b2b0(0, (int)g_004b789c, (int)g_004b78e4, (int)fn_4794e0(hr));
    if (out->hasRgbTexture == 0) {
        out->device->vtbl->Release(out->device);
        out->d3d2->vtbl->Release(out->d3d2);
        fn_45b2b0(0, (int)g_004b78c8);
        return 0;
    }
    out->device->vtbl->EnumTextureFormats(out->device);
    out->device->vtbl->SetRenderState(out->device, 0x16, 1);
    if (zbuffer == 0) {
        out->device->vtbl->SetRenderState(out->device, 7, 0);
        out->device->vtbl->SetRenderState(out->device, 0xe, 0);
    } else {
        out->device->vtbl->SetRenderState(out->device, 7, 1);
        out->device->vtbl->SetRenderState(out->device, 0xe, 1);
        out->device->vtbl->SetRenderState(out->device, 0x17, 4);
    }
    out->device->vtbl->SetRenderState(out->device, 1, 0);
    if (out->field_6d0 == 2)
        out->device->vtbl->SetRenderState(out->device, 9, 2);
    else
        out->device->vtbl->SetRenderState(out->device, 9, 1);
    out->device->vtbl->SetRenderState(out->device, 8, 3);
    out->device->vtbl->SetRenderState(out->device, 0x1b, 1);
    out->device->vtbl->SetRenderState(out->device, 0x2a, 1);
    out->device->vtbl->SetRenderState(out->device, 0x13, out->field_6d8);
    out->device->vtbl->SetRenderState(out->device, 0x14, out->field_6dc);
    if (out->field_6c4 != 0)
        out->device->vtbl->SetRenderState(out->device, 0x21, 1);
    else
        out->device->vtbl->SetRenderState(out->device, 0x21, 0);
    out->device->vtbl->SetRenderState(out->device, 4, 1);
    out->device->vtbl->SetRenderState(out->device, 0x15, out->field_6a8);
    out->device->vtbl->SetRenderState(out->device, 3, 1);
    out->device->vtbl->SetRenderState(out->device, 5, 0);
    out->device->vtbl->SetRenderState(out->device, 5, 0);
    if (out->field_6a4 == 0) {
        out->device->vtbl->SetRenderState(out->device, 0x11, 1);
        out->device->vtbl->SetRenderState(out->device, 0x12, 1);
    } else {
        out->device->vtbl->SetRenderState(out->device, 0x11, 2);
        out->device->vtbl->SetRenderState(out->device, 0x12, 2);
    }
    out->device->vtbl->SetRenderState(out->device, 0x1a, out->field_6a0);
    out->device->vtbl->BeginScene(out->device);
    return 1;
}
