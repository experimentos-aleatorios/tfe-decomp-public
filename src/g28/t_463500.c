/*
 * probes/r_463500/cand.c
 * PORT NOTES: __fastcall(ECX=self), ret 0xC. DD surface lock with SURFACELOST retry.
 */
#include <string.h>
#pragma intrinsic(memset)

typedef struct SurfaceObj {
    int pitch;
    char pad4[8];
    void *lpSurface;
    unsigned int field_10;
    void *ddSurface;
} SurfaceObj;

typedef struct DDSurfaceDesc {
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned char rest[0x64];
} DDSurfaceDesc;

typedef struct DDrawVtbl {
    void *methods[25];
    long (__stdcall *Lock)(void *self, void *rect, DDSurfaceDesc *desc, unsigned int flags, void *event);
} DDrawVtbl;

typedef struct DDrawSurface {
    DDrawVtbl *vtbl;
} DDrawSurface;

extern int g_00a86708;
extern const char g_004b72a4[];
extern const char g_004b72d4[];
extern SurfaceObj *g_005e8ee0;
extern int __fastcall fn_462720(SurfaceObj *obj, int arg);
extern const char *__fastcall fn_471770(long hr);
extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);

int __fastcall t_463500(SurfaceObj *self, void *unused_edx, int a2, int a3, int a4)
{
    DDSurfaceDesc desc;
    long hr;
    DDrawSurface *surf;

    (void)unused_edx;
    (void)a2;
    (void)a3;
    (void)a4;

    if (g_00a86708 != 0 && self->field_10 < 8) {
        g_005e8ee0 = self;
    }

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = 0x6c;
    desc.dwFlags = 8;

    while (1) {
        surf = (DDrawSurface *)self->ddSurface;
        hr = surf->vtbl->Lock(surf, 0, &desc, 0x801, 0);
        switch (hr) {
        case (long)0x887601c2:
            if (fn_462720(self, 0) != 0)
                continue;
            fn_45b2b0(8, g_004b72a4, fn_471770(hr));
            self->lpSurface = 0;
            return 0;
        case 0:
            self->lpSurface = *(void **)((char *)&desc + 0x24);
            self->pitch = *(int *)((char *)&desc + 0x10);
            return 1;
        default:
            fn_45b2b0(8, g_004b72d4, fn_471770(hr));
            self->lpSurface = 0;
            return 0;
        }
    }
}
