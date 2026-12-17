/*
 * probes/r_465ab0/READABLE.c -- Clean C reconstruction of 0x00465ab0 (656 B code / 656 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00465ab0..0x00465d40 (GAME, TU 28), 5 direct callers.
 * - Compiler: MSVC 5.0 SP3 CL.EXE 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Semantics: RenderDevice::UploadTexture -- creates a DirectDraw texture surface
 *   from a software Surface (src), optionally copies its palette (if formatTag is
 *   1 or 2, or DDSCAPS_PALETTE is set), queries IDirectDrawSurface3 / IDirect3DTexture,
 *   loads the texture data from src->srcTex, retrieves its D3D texture handle, allocates
 *   and links a SurfaceNode at self->head, locks/unlocks src around computing
 *   size = pitch * height, updates global counters g_005f1600, g_005f1604, g_005f15fc,
 *   and returns the new texture handle (or 0 on null args / DDERR_NOPALETTEATTACHED /
 *   DDERR_OUTOFVIDEOMEMORY).
 * - Verification: screen.py RESULT: PASS (built=656, target_code=656, target_span=656,
 *   differing=0, relocs=32, issues=[]), lawcheck --strict-code CLEAN, verify.py --plant
 *   PLANT OK.
 */

#include <string.h>

#pragma intrinsic(memset)

typedef struct IComObject IComObject;
typedef struct IComVtbl IComVtbl;
typedef struct SurfaceNode SurfaceNode;

struct IComVtbl {
    int (__stdcall *QueryInterface)(IComObject *self, const void *iid, void **out); /* 0x00 */
    void *unk1[2];
    int (__stdcall *GetHandle)(IComObject *self, const void *desc, int *handle);    /* 0x0c */
    void *unk4;
    int (__stdcall *Load)(IComObject *self, void *src);                             /* 0x14 */
    int (__stdcall *CreateSurface)(IComObject *self, void *desc, IComObject **out,
                                   void *unk);                                      /* 0x18 */
    void *unk7[13];
    int (__stdcall *GetPalette)(IComObject *self, void **pal);                      /* 0x50 */
    void *unk21;
    int (__stdcall *GetSurfaceDesc)(IComObject *self, void *desc);                  /* 0x58 */
    void *unk23[8];
    int (__stdcall *SetPalette)(IComObject *self, void *pal);                       /* 0x7c */
};

struct IComObject {
    IComVtbl *lpVtbl;
};

struct SurfaceNode {
    int size;                  /* +0x00 */
    IComObject *surface;       /* +0x04 */
    IComObject *other;         /* +0x08 */
    IComObject *handleObj;     /* +0x0c */
    int handle;                /* +0x10 */
    SurfaceNode *next;         /* +0x14 */
};

typedef struct Surface {
    int pitch;                 /* +0x00 */
    int width;                 /* +0x04 */
    int height;                /* +0x08 */
    int unk0c[2];
    IComObject *ddSurface;     /* +0x14 */
    int unk18[5];
    int formatTag;             /* +0x2c */
    void *srcTex;              /* +0x30 */
} Surface;

typedef struct RenderDevice {
    char pad0[0x5e0];
    IComObject *ddraw;         /* +0x5e0 */
    int unk5e4;
    const void *srcDesc;       /* +0x5e8 */
    char pad5ec[8];
    SurfaceNode *head;         /* +0x5f4 */
    char pad5f8[0xc8];
    int capsFlags;             /* +0x6c0 */
} RenderDevice;

typedef struct DDSurfaceDesc {
    int dwSize;
    int dwFlags;
    char pad08[0x60];
    int dwCaps;
} DDSurfaceDesc;

#define DDERR_NOPALETTEATTACHED 0x8876023C
#define DDERR_OUTOFVIDEOMEMORY  0x8876017C

extern int g_005f15fc;
extern int g_005f1600;
extern int g_005f1604;
extern const char g_004b7a88[];
extern const char g_004b7aa0[];
extern const char g_004b7ab8[];
extern const char g_004b7ad4[];
extern const char g_004b7af0[];
extern const char g_004b7b18[];
extern const unsigned char g_004aa570[];
extern const unsigned char g_004aa560[];

extern int __cdecl fn_45b2b0(int a1, const char *msg, const char *text);
extern void __fastcall fn_45e770(Surface *s);
extern void __fastcall fn_45e7e0(Surface *s);
extern void * __fastcall fn_45ec00(int size);
extern char * __fastcall fn_4794e0(int hr);

int __fastcall t_465ab0(RenderDevice *self, Surface *src)
{
    DDSurfaceDesc ddsd;
    int newHandle;
    void *srcTex;
    IComObject *surface;
    void *pal;
    IComObject *other;
    int hasPalette;
    IComObject *handleObj;
    IComObject *srcSurf;
    int hr;
    SurfaceNode *node;
    SurfaceNode *head;

    pal = 0;
    hasPalette = 0;
    if (self == 0 || src == 0)
        return 0;

    srcSurf = src->ddSurface;
    srcTex = src->srcTex;
    if (srcSurf == 0 || srcTex == 0)
        return 0;

    if (src->formatTag == 1 || src->formatTag == 2) {
        hr = srcSurf->lpVtbl->GetPalette(srcSurf, &pal);
        if (hr == DDERR_NOPALETTEATTACHED)
            return 0;
        if (hr != 0)
            fn_45b2b0(0, g_004b7b18, fn_4794e0(hr));
        hasPalette = 1;
    }

    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    if (ddsd.dwCaps & 0x100)
        hasPalette = 1;

    srcSurf->lpVtbl->GetSurfaceDesc(srcSurf, &ddsd);
    ddsd.dwCaps = self->capsFlags | 0x4001000;
    ddsd.dwFlags = 0x1007;

    hr = self->ddraw->lpVtbl->CreateSurface(self->ddraw, &ddsd, &surface, 0);
    if (hr == DDERR_OUTOFVIDEOMEMORY)
        return 0;
    if (hr != 0)
        fn_45b2b0(0, g_004b7af0, fn_4794e0(hr));

    hr = surface->lpVtbl->QueryInterface(surface, g_004aa570, (void **)&other);
    if (hr != 0)
        fn_45b2b0(0, g_004b7ad4, fn_4794e0(hr));

    hr = other->lpVtbl->QueryInterface(other, g_004aa560, (void **)&handleObj);
    if (hr != 0)
        fn_45b2b0(0, g_004b7ad4, fn_4794e0(hr));

    if (hasPalette != 0) {
        hr = other->lpVtbl->SetPalette(other, pal);
        if (hr != 0)
            fn_45b2b0(0, g_004b7a88, fn_4794e0(hr));
    }

    hr = handleObj->lpVtbl->Load(handleObj, srcTex);
    if (hr != 0)
        fn_45b2b0(0, g_004b7ab8, fn_4794e0(hr));

    hr = handleObj->lpVtbl->GetHandle(handleObj, self->srcDesc, &newHandle);
    if (hr != 0)
        fn_45b2b0(0, g_004b7aa0, fn_4794e0(hr));

    head = self->head;
    node = (SurfaceNode *)fn_45ec00(0x18);
    node->handleObj = handleObj;
    node->surface = surface;
    node->other = other;
    node->handle = newHandle;
    node->next = head;
    fn_45e770(src);
    node->size = src->height * src->pitch;
    fn_45e7e0(src);
    self->head = node;
    g_005f1600 += node->size;
    g_005f1604 += node->size;
    g_005f15fc++;
    return node->handle;
}
