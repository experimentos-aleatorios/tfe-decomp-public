/*
 * probes/r_465760/READABLE.c -- Clean C reconstruction of 0x00465760 (549 B code / 560 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00465760..0x00465990 (TU 28, GAME).
 * - Semantics: Creates Direct3D viewport via lpD3D->CreateViewport, attaches it to
 *   lpD3DDevice via AddViewport, configures D3DVIEWPORT2 (width/height/clip/Z), calls
 *   SetViewport2 and SetCurrentViewport, creates background material via fn_465510
 *   (p, r=0.0f, g=0.0f, b=0.0f, hTex=0), fetches its handle via GetHandle, and binds
 *   it via SetBackground. Releases COM interfaces and logs errors via fn_45b2b0 /
 *   fn_464770 / fn_4794e0 on failure.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Note on .rdata: Emits 8 B unreferenced float pool (0.0f, 1.0f), identical to
 *   same-TU sibling src/g28/t_465510.c (which already owns PC.EXE .rdata 0x004aa3bc..0x004aa3c4
 *   because both functions shared one TU float pool).
 * - Verification: 560/560 B (549 B code), 0 differing bytes, 19 relocs exact,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <string.h>

typedef struct D3DViewport2 {
    unsigned int dwSize;
    unsigned int dwX;
    unsigned int dwY;
    unsigned int dwWidth;
    unsigned int dwHeight;
    float dvClipX;
    float dvClipY;
    float dvClipWidth;
    float dvClipHeight;
    float dvMinZ;
    float dvMaxZ;
} D3DViewport2;

typedef struct Obj465760 {
    unsigned char pad_00[0x5b4];
    unsigned int width;
    unsigned int height;
    unsigned char pad_5bc[0x28];
    void *lpD3D;
    void *lpD3DDevice;
    unsigned char pad_5ec[4];
    void *lpViewport;
    void *materials[4];
    int num_materials;
    unsigned char pad_608[4];
    void *lpBgMaterial;
} Obj465760;

extern const char g_004b789c[];
extern const char g_004b7968[];
extern const char g_004b7984[];
extern const char g_004b79a8[];
extern const char g_004b79c8[];
extern const char g_004b79e4[];
extern const char g_004b79f8[];
extern const char g_004b7a0c[];

extern int __cdecl fn_45b2b0(int a1, const char *fmt, ...);
extern void __fastcall fn_464770(const char *msg, long hr);
extern void * __fastcall fn_465510(Obj465760 *p, float r, float g, float b, unsigned int hTex);
extern const char * __fastcall fn_4794e0(long hr);

int __fastcall t_465760(Obj465760 *p)
{
    D3DViewport2 vp;
    unsigned int hMat;
    long hr;

    hr = ((long (__stdcall *)(void *, void **, void *))(*(void ***)p->lpD3D)[6])(p->lpD3D, &p->lpViewport, 0);
    if (hr != 0) {
        ((void (__stdcall *)(void *))(*(void ***)p->lpD3DDevice)[2])(p->lpD3DDevice);
        ((void (__stdcall *)(void *))(*(void ***)p->lpD3D)[2])(p->lpD3D);
        fn_45b2b0(0, g_004b7a0c);
        return 0;
    }

    hr = ((long (__stdcall *)(void *, void *))(*(void ***)p->lpD3DDevice)[6])(p->lpD3DDevice, p->lpViewport);
    if (hr != 0) {
        ((void (__stdcall *)(void *))(*(void ***)p->lpD3DDevice)[2])(p->lpD3DDevice);
        ((void (__stdcall *)(void *))(*(void ***)p->lpD3DDevice)[2])(p->lpD3DDevice);
        ((void (__stdcall *)(void *))(*(void ***)p->lpD3D)[2])(p->lpD3D);
        fn_464770(g_004b79f8, hr);
        return 0;
    }

    memset(&vp, 0, sizeof(vp));
    vp.dwSize = sizeof(D3DViewport2);
    vp.dwX = 0;
    vp.dwY = 0;
    vp.dwWidth = p->width;
    vp.dwHeight = p->height;
    vp.dvClipX = 0.0f;
    vp.dvClipY = 0.0f;
    vp.dvClipWidth = (float)p->width;
    vp.dvClipHeight = (float)p->height;
    vp.dvMinZ = 0.0f;
    vp.dvMaxZ = 1.0f;

    hr = ((long (__stdcall *)(void *, D3DViewport2 *))(*(void ***)p->lpViewport)[17])(p->lpViewport, &vp);
    if (hr != 0) {
        ((void (__stdcall *)(void *))(*(void ***)p->lpD3DDevice)[2])(p->lpD3DDevice);
        ((void (__stdcall *)(void *))(*(void ***)p->lpD3D)[2])(p->lpD3D);
        fn_464770(g_004b79e4, hr);
        return 0;
    }

    hr = ((long (__stdcall *)(void *, void *))(*(void ***)p->lpD3DDevice)[13])(p->lpD3DDevice, p->lpViewport);
    if (hr != 0) {
        ((void (__stdcall *)(void *))(*(void ***)p->lpViewport)[2])(p->lpViewport);
        ((void (__stdcall *)(void *))(*(void ***)p->lpD3DDevice)[2])(p->lpD3DDevice);
        ((void (__stdcall *)(void *))(*(void ***)p->lpD3D)[2])(p->lpD3D);
        fn_464770(g_004b79c8, hr);
        return 0;
    }

    p->lpBgMaterial = fn_465510(p, 0.0f, 0.0f, 0.0f, 0);
    if (p->lpBgMaterial == 0) {
        fn_45b2b0(0, g_004b79a8);
    }

    hr = ((long (__stdcall *)(void *, void *, unsigned int *))(*(void ***)p->lpBgMaterial)[5])(p->lpBgMaterial, p->lpD3DDevice, &hMat);
    if (hr != 0) {
        fn_45b2b0(0, g_004b789c, g_004b7984, fn_4794e0(hr));
    }

    hr = ((long (__stdcall *)(void *, unsigned int))(*(void ***)p->lpViewport)[8])(p->lpViewport, hMat);
    if (hr != 0) {
        fn_45b2b0(0, g_004b789c, g_004b7968, fn_4794e0(hr));
    }

    return 1;
}
