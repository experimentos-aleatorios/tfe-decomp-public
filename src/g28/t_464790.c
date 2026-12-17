#include <string.h>

/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00464790 (TU 28), __stdcall, 6 stack args (ret 0x18).
 * Direct3D2 EnumDevices callback: populates a 0x6e8-byte device descriptor
 * from the caller's D3DDEVICEDESC, creates a temporary DirectDraw surface
 * and Direct3D2 device (with a 100x100 RGB555 fallback surface if the first
 * CreateDevice fails), enumerates supported texture formats via fn_465030,
 * releases temporary COM objects, and registers the record via fn_464f40.
 */
#pragma intrinsic(memset)

/* ---- Direct3D2 D3DDEVICEDESC (subset of accessed fields) ------------- */
typedef struct D3DDevDesc {
    int dwSize;                  /* 0x00 */
    unsigned int dwFlags;        /* 0x04 */
    int dcmColorModel;           /* 0x08 */
    unsigned int dwDevCaps;      /* 0x0c */
    int pad10[22];               /* 0x10 .. 0x68 */
    unsigned int dwMiscCaps;     /* 0x68 */
    unsigned int dwRasterCaps;   /* 0x6c */
    int dwZCmpCaps;              /* 0x70 */
    unsigned int dwSrcBlendCaps; /* 0x74 */
    unsigned int dwDestBlendCaps;/* 0x78 */
    int dwAlphaCmpCaps;          /* 0x7c */
    unsigned int dwShadeCaps;    /* 0x80 */
    unsigned int dwTextureCaps;  /* 0x84 */
    unsigned int dwTexFilterCaps;/* 0x88 */
    unsigned int dwTexBlendCaps; /* 0x8c */
    int pad90[4];                /* 0x90 .. 0xa0 */
    unsigned int dwZBufBitDepth; /* 0xa0 */
} D3DDevDesc;

/* ---- DDSURFACEDESC (0x6c bytes) -------------------------------------- */
typedef struct DDSurfDesc {
    unsigned int dwSize;         /* 0x00 */
    unsigned int dwFlags;        /* 0x04 */
    unsigned int dwHeight;       /* 0x08 */
    unsigned int dwWidth;        /* 0x0c */
    char pad10[0x38];            /* 0x10 .. 0x48 */
    unsigned int pfSize;         /* 0x48 */
    unsigned int pfFlags;        /* 0x4c */
    unsigned int pfFourCC;       /* 0x50 */
    unsigned int pfBitCount;     /* 0x54 */
    unsigned int pfRBitMask;     /* 0x58 */
    unsigned int pfGBitMask;     /* 0x5c */
    unsigned int pfBBitMask;     /* 0x60 */
    unsigned int pfABitMask;     /* 0x64 */
    unsigned int dwCaps;         /* 0x68 */
} DDSurfDesc;

/* ---- D3D device descriptor buffer (0x6e8 bytes) ---------------------- */
typedef struct DevDesc {
    int field_000;              /* 0x000 */
    int field_004;              /* 0x004 */
    char pad_008[0x5b4];        /* 0x008 .. 0x5bc */
    int field_5bc;              /* 0x5bc */
    int field_5c0;              /* 0x5c0 */
    int field_5c4;              /* 0x5c4 */
    int field_5c8;              /* 0x5c8 */
    int field_5cc;              /* 0x5cc */
    int field_5d0;              /* 0x5d0 */
    int field_5d4;              /* 0x5d4 */
    int field_5d8;              /* 0x5d8 */
    int field_5dc;              /* 0x5dc */
    char pad_5e0[0x30];         /* 0x5e0 .. 0x610 */
    int field_610;              /* 0x610 */
    int field_614;              /* 0x614 */
    char name[0x60];            /* 0x618 .. 0x678 */
    int field_678;              /* 0x678 */
    int field_67c;              /* 0x67c */
    int field_680;              /* 0x680 */
    int field_684;              /* 0x684 */
    int field_688;              /* 0x688 */
    int field_68c;              /* 0x68c */
    int field_690;              /* 0x690 */
    int field_694;              /* 0x694 */
    int field_698;              /* 0x698 */
    int field_69c;              /* 0x69c */
    int field_6a0;              /* 0x6a0 */
    int field_6a4;              /* 0x6a4 */
    int field_6a8;              /* 0x6a8 */
    char pad_6ac[0x14];         /* 0x6ac .. 0x6c0 */
    int field_6c0;              /* 0x6c0 */
    int field_6c4;              /* 0x6c4 */
    int field_6c8;              /* 0x6c8 */
    int field_6cc;              /* 0x6cc */
    int field_6d0;              /* 0x6d0 */
    int field_6d4;              /* 0x6d4 */
    int field_6d8;              /* 0x6d8 */
    int field_6dc;              /* 0x6dc */
    int field_6e0;              /* 0x6e0 */
    int field_6e4;              /* 0x6e4 */
} DevDesc;

/* ---- COM interfaces -------------------------------------------------- */
typedef struct IUnknownVtbl {
    long (__stdcall *QueryInterface)(void *self, const void *riid, void **ppv);
    unsigned long (__stdcall *AddRef)(void *self);
    unsigned long (__stdcall *Release)(void *self);
} IUnknownVtbl;

typedef struct IUnknownObj {
    IUnknownVtbl *vtbl;
} IUnknownObj;

typedef struct DDrawVtbl {
    void *m00, *m04, *m08, *m0c, *m10, *m14;
    long (__stdcall *CreateSurface)(void *self, DDSurfDesc *desc, void **surf, void *outer);
    void *m1c, *m20, *m24, *m28, *m2c, *m30, *m34, *m38, *m3c, *m40, *m44, *m48, *m4c;
    long (__stdcall *SetCooperativeLevel)(void *self, void *hwnd, unsigned long flags);
} DDrawVtbl;

typedef struct DDrawObj {
    DDrawVtbl *vtbl;
} DDrawObj;

typedef struct D3DVtbl {
    void *m00, *m04, *m08, *m0c, *m10, *m14, *m18, *m1c;
    long (__stdcall *CreateDevice)(void *self, const void *guid, void *surface, void **device);
    long (__stdcall *EnumTextureFormats)(void *self, void *cb, void *ctx);
} D3DVtbl;

typedef struct D3DObj {
    D3DVtbl *vtbl;
} D3DObj;

/* ---- externals / globals --------------------------------------------- */
__declspec(dllimport) char *__stdcall lstrcpyA(char *dst, const char *src);

extern int __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern int __fastcall fn_464f40(DevDesc *self);
extern const char *__fastcall fn_4794e0(int hr);
extern int __stdcall fn_465030(void *desc, void *ctx);

extern int g_005ea760;
extern int g_005f15e8;
extern int g_005f15ec;
extern int g_005f15f0;
extern int g_005f15f4;
extern int g_004b7810;
extern int g_004b7814;
extern int g_004b7818;
extern int g_004b781c;
extern int g_00546ae8;
extern void *g_00a86130;
extern const char g_004b7828[];
extern const char g_004b7848[];
extern const char g_004b7864[];
extern DDrawObj *g_005ea75c;
extern D3DObj *g_005ea764;

typedef struct Primary {
    void *field0;
    void *field4;
    void *surface;
} Primary;
extern Primary *g_00a866d8;

int __stdcall t_464790(const int *guid, const char *name, int a3,
                       D3DDevDesc *rec, int a5, int a6)
{
    void *surface;
    void *device;
    DDSurfDesc desc;
    DevDesc buf;
    unsigned int flags, devCaps, miscCaps, rasterCaps, srcBlend, destBlend;
    unsigned int shadeCaps, texCaps, texFilter, texBlend, zBufDepth;
    int hr;

    (void)a3;
    (void)a5;
    (void)a6;

    memset(&buf, 0, sizeof(buf));

    flags = rec->dwFlags;
    device = 0;
    surface = 0;
    if (!(flags & 0x40))
        return 1;

    buf.field_610 = 1;
    buf.field_69c = 0;
    if ((flags & 2) && (rec->dwDevCaps & 0x400))
        buf.field_69c = 1;

    if (!g_005ea760) {
        buf.field_5cc = 0;
    } else {
        buf.field_5cc = 1;
        buf.field_5bc = g_005f15e8;
        buf.field_5c0 = g_005f15ec;
        buf.field_5c4 = g_005f15f0;
        buf.field_5c8 = g_005f15f4;
    }

    buf.field_614 = 1;
    if ((flags & 1) && rec->dcmColorModel == 2)
        buf.field_614 = 1;

    memcpy(&buf.field_5d0, guid, 16);

    lstrcpyA(buf.name, name);

    if (!(rec->dwFlags & 0x40))
        return 1;

    texCaps = rec->dwTextureCaps;
    if (!(texCaps & 1))
        return 1;

    zBufDepth = rec->dwZBufBitDepth;
    buf.field_678 = 0;
    if (zBufDepth & 0x100)
        buf.field_678 = 0x20;
    if (zBufDepth & 0x200)
        buf.field_678 = 0x18;
    if (zBufDepth & 0x800)
        buf.field_678 = 8;
    if (zBufDepth & 0x400)
        buf.field_678 = 0x10;

    texBlend = rec->dwTexBlendCaps;
    buf.field_67c = 0;
    if (texBlend != 0 || texCaps != 0)
        buf.field_67c = 1;

    buf.field_6a8 = 2;
    if (texBlend & 8)
        buf.field_6a8 = 4;

    shadeCaps = rec->dwShadeCaps;
    buf.field_6d0 = 1;
    if (shadeCaps & 8)
        buf.field_6d0 = 2;

    buf.field_6d4 = 0;
    if (shadeCaps & 0x80)
        buf.field_6d4 = 1;
    if (shadeCaps & 0x200)
        buf.field_6d4 = 2;

    srcBlend = rec->dwSrcBlendCaps;
    buf.field_6d8 = 2;
    if (srcBlend & 0x800)
        buf.field_6d8 = 0xc;
    if (srcBlend & 0x10)
        buf.field_6d8 = 5;

    destBlend = rec->dwDestBlendCaps;
    buf.field_6dc = 1;
    if (destBlend & 0x1000)
        buf.field_6dc = 0xd;
    if (destBlend & 0x20)
        buf.field_6dc = 6;

    buf.field_6cc = 0;
    buf.field_6c4 = 0;
    if (destBlend & 2)
        buf.field_6e0 = 1;
    else
        buf.field_6e0 = 0;

    if (shadeCaps & 0x2000) {
        buf.field_6cc = 1;
        buf.field_6c4 = 1;
    }
    if (shadeCaps & 0x8000) {
        buf.field_6cc = 2;
        buf.field_6c4 = 1;
    }
    if (shadeCaps & 0x1000) {
        buf.field_6cc = 1;
        buf.field_6c4 = 0;
    }
    if (shadeCaps & 0x4000) {
        buf.field_6cc = 2;
        buf.field_6c4 = 0;
    }

    rasterCaps = rec->dwRasterCaps;
    buf.field_6c8 = 0;
    if ((rasterCaps | 0x80) != 0) {
        if (shadeCaps & 0x40000)
            buf.field_6c8 = 1;
        if (shadeCaps & 0x80000)
            buf.field_6c8 = 2;
    }

    buf.field_6a0 = 0;
    if (rasterCaps & 1)
        buf.field_6a0 = 1;

    texFilter = rec->dwTexFilterCaps;
    buf.field_6a4 = 0;
    if (texFilter & 2)
        buf.field_6a4 = 1;

    if (texCaps & 4)
        buf.field_694 = 1;

    buf.field_680 = 1;
    if (texCaps & 2)
        buf.field_688 = 1;
    if (texCaps & 0x20)
        buf.field_684 = 1;
    if (texCaps & 8)
        buf.field_68c = 1;
    if (texFilter & 2)
        buf.field_690 = 1;

    miscCaps = rec->dwMiscCaps;
    buf.field_698 = 0;
    if (miscCaps & 0x20)
        buf.field_698 = 1;

    devCaps = rec->dwDevCaps;
    buf.field_6c0 = 0x4000;
    if (devCaps & 0x100)
        buf.field_6c0 = 0x800;
    if (g_00546ae8 != 0 && (devCaps & 0x1000))
        buf.field_6c0 = 0x20004000;

    /* ---- create the DirectDraw surface and Direct3D2 device ---------- */
    if ((void *)g_005ea75c != g_00a866d8->field0) {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = 0x6c;
        desc.dwFlags = 1;
        desc.dwCaps = 0x2200;

        g_005ea75c->vtbl->SetCooperativeLevel(g_005ea75c, g_00a86130, 0x15);
        g_005ea75c->vtbl->CreateSurface(g_005ea75c, &desc, &surface, 0);
        g_005ea75c->vtbl->SetCooperativeLevel(g_005ea75c, g_00a86130, 8);
    } else {
        surface = g_00a866d8->surface;
    }

    if (surface != 0) {
        g_005ea764->vtbl->CreateDevice(g_005ea764, guid, surface, &device);

        if (device == 0) {
            if (surface != 0)
                ((IUnknownObj *)surface)->vtbl->Release(surface);

            desc.dwWidth = 100;
            desc.dwHeight = 100;
            surface = 0;
            desc.dwSize = 0x6c;
            desc.dwFlags = 0x1007;
            desc.dwCaps = 0x6040;
            desc.pfSize = 0x20;
            desc.pfFlags = 0x40;
            desc.pfFourCC = 0;
            desc.pfBitCount = 0x10;
            desc.pfRBitMask = 0x7c00;
            desc.pfGBitMask = 0x3e0;
            desc.pfBBitMask = 0x1f;
            desc.pfABitMask = 0;

            hr = g_005ea75c->vtbl->CreateSurface(g_005ea75c, &desc, &surface, 0);
            if (hr != 0) {
                fn_45b2b0(0, g_004b7864, fn_4794e0(hr));
                return 1;
            }

            if (surface != 0) {
                hr = g_005ea764->vtbl->CreateDevice(g_005ea764, guid, surface, &device);
                if (hr != 0) {
                    fn_45b2b0(0, g_004b7848,
                              fn_4794e0(((IUnknownObj *)surface)->vtbl->Release(surface)));
                    return 1;
                }
            }
        }
    }

    if (surface != 0 && device != 0) {
        g_004b7810 = 0xffff;
        g_004b7814 = 0xffff;
        g_004b7818 = 0xffff;
        g_004b781c = 0xffff;

        hr = ((D3DObj *)device)->vtbl->EnumTextureFormats(device, (void *)fn_465030, &buf);
        if (hr != 0) {
            ((IUnknownObj *)device)->vtbl->Release(device);
            if ((void *)g_005ea75c != g_00a866d8->field0)
                ((IUnknownObj *)surface)->vtbl->Release(surface);
            fn_45b2b0(0, g_004b7828, fn_4794e0(hr));
            return 0;
        }

        ((IUnknownObj *)device)->vtbl->Release(device);
        if (surface != 0 && (void *)g_005ea75c != g_00a866d8->field0)
            ((IUnknownObj *)surface)->vtbl->Release(surface);
    }

    fn_464f40(&buf);
    return 1;
}
