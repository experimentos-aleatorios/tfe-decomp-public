#include <stdlib.h>
/*
 * PORT NOTES (t_472d50, TU31, 0x00472d50):
 * - __fastcall: ecx = ctx. FPO frame 0x184, pushes ebx,ebp,esi,edi.
 * - Queries a Direct3D device for caps / available / non-local vidmem.
 * - Fills MemInfo at ctx+0x584; returns 1 on success, 0 on failure.
 */
#include <string.h>
#include <windows.h>

#pragma intrinsic(memset)

typedef struct D3DDev {
    void **vt;
} D3DDev;

typedef struct D3DWrap {
    char pad0[4];
    D3DDev *dev;
    char pad8[0x0C];
    int field14;
} D3DWrap;

typedef struct MemInfo {
    unsigned int v0;
    unsigned int v1;
    unsigned int nl0;
    unsigned int nl1;
    unsigned int flags1;
    unsigned int flags2;
} MemInfo;

typedef struct Ctx {
    char pad0[0x578];
    D3DWrap *d3d;
    char pad57c[8];
    MemInfo mem;
} Ctx;

typedef struct DDCaps {
    unsigned int dwSize;
    unsigned int dwCaps;
    char pad[0x164];
} DDCaps;

extern HDC g_00a8612c;
extern const char g_004bc670[];
extern const char g_004bc68c[];
extern const char g_004bc6a8[];

int __cdecl fn_45b2b0(int a, const char *b);
void __cdecl fn_45b3c0(const char *fmt, ...);

int __fastcall t_472d50(Ctx *ctx)
{
    D3DWrap *d3d = ctx->d3d;
    MemInfo *mem = &ctx->mem;
    int flag;
    int x;
    int outA;
    int outB;
    int outC;
    int outD;
    DDCaps caps;
    long hr;

    memset(mem, 0, sizeof(*mem));
    if (d3d->dev == NULL)
        return 0;

    flag = 0;
    memset(&caps, 0, sizeof(caps));
    caps.dwSize = sizeof(caps);
    hr = ((long (__stdcall *)(D3DDev *, DDCaps *, int))d3d->dev->vt[11])(d3d->dev, &caps, 0);
    if (hr != 0) {
        fn_45b2b0(0, g_004bc6a8);
        return 0;
    }

    if (caps.dwCaps & 0x02000000) {
        mem->flags1 = 1;
        mem->flags2 = 0;
    } else {
        mem->flags2 = 1;
        if (caps.dwCaps & 0x08000000)
            mem->flags1 = 1;
    }

    flag = 0x4000;
    hr = ((long (__stdcall *)(D3DDev *, int *, int *, int *))d3d->dev->vt[23])(d3d->dev, &flag, &outB, &outD);
    if (hr != 0) {
        fn_45b3c0(g_004bc68c);
        return 0;
    }
    mem->v0 = outD;
    mem->v1 = outB;

    if (d3d->field14 == 0) {
        x = GetDeviceCaps(g_00a8612c, 12) * GetSystemMetrics(0) * GetSystemMetrics(1) / 8;
        mem->v1 += x;
        mem->v0 += x;
    }

    flag = 0x20000000;
    hr = ((long (__stdcall *)(D3DDev *, int *, int *, int *))d3d->dev->vt[23])(d3d->dev, &flag, &outA, &outC);
    if (hr != 0) {
        fn_45b3c0(g_004bc670);
        return 0;
    }
    mem->nl1 = outA;
    mem->nl0 = outC;
    return 1;
}
