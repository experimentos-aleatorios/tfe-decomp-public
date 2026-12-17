/*
 * probes/r_466410/cand.c -- reconstruction of 0x00466410
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466410.. (TU 28/GAME)
 * - __fastcall, ecx = self (Obj*). Returns int.
 * - Queries IDirectDrawSurface::GetAvailableVidMem (vtbl +0x5c) twice:
 *   once with caps 0x4000 ('Video'), once with 0x1000 ('Texture').
 * - On failure logs "D3D error in %s : %s" via fn_45b2b0.
 * - Returns texFree if videoFree != texFree, else 0.
 */

typedef struct Surface Surface;

typedef struct SurfaceVtbl {
    void *pad[23];
    long (__stdcall *GetAvailableVidMem)(Surface *self, void *caps, unsigned int *total, unsigned int *free);
} SurfaceVtbl;

struct Surface {
    SurfaceVtbl *vtbl;
};

typedef struct Inner {
    char pad[4];
    Surface *surface;
} Inner;

typedef struct Obj {
    char pad[0x578];
    Inner *inner;
} Obj;

extern const char g_004b789c[];
extern const char g_004b7cb4[];
extern const char g_004b7c98[];

extern char * __fastcall fn_4794e0(int a1);
extern int __cdecl fn_45b2b0(int a1, int a2, int a3, int a4);

int __fastcall t_466410(Obj *self)
{
    Inner *inner;
    unsigned int caps;
    unsigned int videoFree;
    unsigned int texFree;
    unsigned int videoTotal;
    unsigned int texTotal;

    inner = self->inner;
    if (inner->surface == 0) {
        return 0;
    }

    caps = 0x4000;
    {
        long hr = inner->surface->vtbl->GetAvailableVidMem(inner->surface, &caps, &videoTotal, &videoFree);
        if (hr != 0) {
            fn_45b2b0(0, g_004b789c, g_004b7cb4, fn_4794e0((int)hr));
        }
    }

    caps = 0x1000;
    {
        long hr = inner->surface->vtbl->GetAvailableVidMem(inner->surface, &caps, &texTotal, &texFree);
        if (hr != 0) {
            fn_45b2b0(0, g_004b789c, g_004b7c98, fn_4794e0((int)hr));
        }
    }

    if (videoFree != texFree) {
        return (int)texFree;
    }
    return 0;
}
