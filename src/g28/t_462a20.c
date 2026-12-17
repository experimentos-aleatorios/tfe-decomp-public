/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00462a20..0x00462d8f (TU 28, GAME, 876 B code / 880 B span).
 * DirectDraw surface creation/attachment & IDirectDrawSurface3/IDirect3DTexture2
 * QueryInterface builder (MSVC 5.0 SP3 /nologo /Gr /O2 /c).
 */

#include <string.h>

#pragma intrinsic(memset)

typedef unsigned int DWORD;
typedef unsigned char BYTE;

typedef struct IComObject IComObject;
typedef struct IComVtbl IComVtbl;

struct IComVtbl {
    int (__stdcall *QueryInterface)(IComObject *self, const void *iid, void **out); /* 0x00 */
    void *unk1[5];
    int (__stdcall *CreateSurface)(IComObject *self, void *desc, IComObject **out,
                                   void *unk);                                      /* 0x18 */
    void *unk7[5];
    int (__stdcall *GetAttachedSurface)(IComObject *self, void *caps,
                                        IComObject **out);                          /* 0x30 */
    void *unk13[9];
    int (__stdcall *GetSurfaceDesc)(IComObject *self, void *desc);                  /* 0x58 */
    void *unk23[5];
    int (__stdcall *SetClipper)(IComObject *self, void *clipper);                   /* 0x70 */
};

struct IComObject {
    IComVtbl *lpVtbl;
};

typedef struct DevSub {
    int unk00;
    IComObject *ddraw;          /* +0x04 */
    IComObject *primarySurface; /* +0x08 */
    void *clipper;              /* +0x0c */
} DevSub;

typedef struct DevObj {
    BYTE pad0[0x08];
    int field_08;               /* +0x08 */
    BYTE pad0c[0x558];
    int field_564;              /* +0x564 */
    int field_568;              /* +0x568 */
    BYTE pad56c[0x0c];
    DevSub *sub;                /* +0x578 */
} DevObj;

typedef struct SurfaceObj {
    int field_00;
    int width;                  /* +0x04 */
    int height;                 /* +0x08 */
    int field_0c;
    int type;                   /* +0x10 */
    IComObject *surface3;       /* +0x14 */
    int field_18;
    int field_1c;               /* +0x1c */
    int field_20;
    int field_24;
    IComObject *surface;        /* +0x28 */
    int field_2c;               /* +0x2c */
    void *field_30;             /* +0x30 */
    DevObj *field_34;           /* +0x34 */
} SurfaceObj;

typedef struct DDSurfDesc {
    DWORD dwSize;               /* +0x00 */
    DWORD dwFlags;              /* +0x04 */
    DWORD dwHeight;             /* +0x08 */
    DWORD dwWidth;              /* +0x0c */
    DWORD lPitch;               /* +0x10 */
    DWORD dwBackBufferCount;    /* +0x14 */
    BYTE pad18[0x30];
    BYTE ddpfPixelFormat[0x20]; /* +0x48 */
    DWORD dwCaps;               /* +0x68 */
} DDSurfDesc; /* 0x6c */

typedef struct PixFmtInfo {
    int field_00;
    int pad[12];
} PixFmtInfo; /* 0x34 */

extern DWORD g_00546b50;
extern const unsigned char g_004aa560[];
extern const unsigned char g_004aa570[];
extern const char g_004b700c[];
extern const char g_004b7028[];
extern const char g_004b7044[];
extern const char g_004b7068[];
extern const char g_004b708c[];
extern const char g_004b70a8[];
extern const char g_004b70cc[];
extern const char g_004b70e4[];
extern const char g_004b70fc[];

extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern IComObject * __fastcall fn_4627c0(SurfaceObj *surf, unsigned int mode);
extern void __fastcall fn_462d90(SurfaceObj *self, unsigned long key);
extern const char * __fastcall fn_471770(int hr);
extern void __fastcall fn_472450(PixFmtInfo *info, int fmt);
extern int __fastcall fn_472f20(void *pf);

int __fastcall t_462a20(DevObj *self, SurfaceObj *surf, int a3, int a4, unsigned int mode)
{
    PixFmtInfo pixFmt;
    DDSurfDesc ddsd;
    void *lpTex;
    DWORD caps;
    IComObject *lpSurf3;
    IComObject *lpSurf;
    DevSub *sub;
    int hr;

    sub = self->sub;
    if (sub->ddraw == 0)
        return 0;

    memset(&ddsd, 0, sizeof(ddsd));
    surf->field_34 = self;
    ddsd.dwSize = sizeof(ddsd);
    switch (mode - 1) {
    case 0:
        if (self->field_568 == 0 && self->field_08 != 1) {
            ddsd.dwFlags = 0x21;
            ddsd.dwCaps = 0x2218;
            ddsd.dwBackBufferCount = self->field_08 - 1;
        } else {
            ddsd.dwFlags = 1;
            ddsd.dwCaps = 0x2200;
        }
        hr = sub->ddraw->lpVtbl->CreateSurface(sub->ddraw, &ddsd, &lpSurf, 0);
        if (hr != 0) {
            fn_45b2b0(8, g_004b70fc, fn_471770(hr));
            return 0;
        }
        sub->primarySurface = lpSurf;
        if (self->field_564 != 0 || self->field_568 != 0) {
            if (self->field_564 == 0x200) {
                memset(&ddsd, 0, sizeof(ddsd));
                ddsd.dwSize = sizeof(ddsd);
                ddsd.dwFlags = 0xff9ee;
                if (lpSurf->lpVtbl->GetSurfaceDesc(lpSurf, &ddsd) != 0) {
                    fn_45b2b0(8, g_004b70e4);
                    return 0;
                }
                surf->width = ddsd.dwWidth;
                surf->height = ddsd.dwHeight;
            }
            if (lpSurf->lpVtbl->SetClipper(lpSurf, sub->clipper) != 0) {
                fn_45b2b0(8, g_004b70cc);
                return 0;
            }
        }
        break;
    case 1:
        caps = 4;
        if (sub->primarySurface->lpVtbl->GetAttachedSurface(sub->primarySurface, &caps, &lpSurf) != 0) {
            fn_45b2b0(8, g_004b70a8);
            return 0;
        }
        memset(&ddsd, 0, sizeof(ddsd));
        ddsd.dwSize = sizeof(ddsd);
        ddsd.dwFlags = 0xff9ee;
        if (lpSurf->lpVtbl->GetSurfaceDesc(lpSurf, &ddsd) != 0) {
            fn_45b2b0(8, g_004b708c);
            return 0;
        }
        if (ddsd.dwCaps & 0x800) {
            surf->type = 8;
        } else {
            surf->type = 4;
        }
        break;
    case 2:
        fn_45b2b0(8, g_004b700c);
        return 0;
    case 3:
        lpSurf = fn_4627c0(surf, mode);
        break;
    case 4:
        lpSurf = fn_4627c0(surf, mode);
        break;
    case 5:
        lpSurf = fn_4627c0(surf, mode);
        break;
    case 6:
        fn_45b2b0(8, g_004b700c);
        return 0;
    case 7:
        lpSurf = fn_4627c0(surf, mode);
        break;
    default:
        fn_45b2b0(8, g_004b700c);
        return 0;
    }

    if (lpSurf == 0)
        return 0;

    hr = lpSurf->lpVtbl->QueryInterface(lpSurf, g_004aa570, (void **)&lpSurf3);
    if (hr != 0) {
        fn_45b2b0(8, g_004b7068, fn_471770(hr));
        return 0;
    }

    surf->surface = lpSurf;
    surf->surface3 = lpSurf3;
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = 0xff9ee;

    if (lpSurf->lpVtbl->GetSurfaceDesc(lpSurf, &ddsd) != 0) {
        fn_45b2b0(8, g_004b7044);
        return 0;
    }

    if (surf->type != 6) {
        surf->field_2c = fn_472f20(ddsd.ddpfPixelFormat);
        fn_472450(&pixFmt, surf->field_2c);
        surf->field_1c = pixFmt.field_00;
        fn_462d90(surf, 0);
    }

    switch (surf->type) {
    case 8:
        g_00546b50 += surf->height * ddsd.lPitch;
        return 1;
    case 6:
        hr = lpSurf3->lpVtbl->QueryInterface(lpSurf3, g_004aa560, &lpTex);
        if (hr != 0) {
            fn_45b2b0(8, g_004b7028, fn_471770(hr));
            return 0;
        }
        surf->field_30 = lpTex;
        break;
    }
    return 1;
}
