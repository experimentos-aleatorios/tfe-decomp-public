/* cand.c */
#include <stddef.h>
#include <string.h>
#pragma intrinsic(memset)

typedef struct Raster {
    unsigned int size;
    int width;
    int height;
    void *pixels;
    unsigned int field10;
    int unknown14[2];
    unsigned int depth;
    int owned;
    int unknown24;
    int unknown28;
    int pixelFormat;
    int unknown30[2];
} Raster;

extern int g_00a866c8;
extern int g_00a86728;
extern const char g_004b6a6c[];

extern void *__fastcall fn_45ec10(int a1, int size);
extern int __cdecl fn_45b2b0(int a1, int a2, int a3, ...);
extern int __fastcall fn_462a20(Raster **ppPrev, Raster *r, int width, int height,
                                unsigned int flags);
extern void __fastcall fn_45ee00(Raster *r);
extern void __fastcall fn_45d8a0(Raster *r);

Raster *__fastcall t_45d6d0(Raster **ppPrev, int width, int height,
                            unsigned int depth, unsigned int flags)
{
    Raster *r;
    Raster *prev;

    r = (Raster *)fn_45ec10((int)flags, sizeof(Raster));
    if (r == 0)
        return 0;

    if (g_00a866c8 != 0 && flags == 4)
        flags = 8;

    memset(r, 0, sizeof(Raster));

    {
        unsigned int d = depth;
        r->depth = d;
        r->height = height;
        r->width = width;
        r->size = (d >> 3) * (unsigned short)r->width;
        r->field10 = flags;
    }

    switch (depth) {
    case 8:
        r->pixelFormat = 2;
        break;
    case 16:
        r->pixelFormat = 4;
        break;
    case 24:
        r->pixelFormat = 0x20;
        break;
    case 32:
        r->pixelFormat = 0x80;
        break;
    default:
        fn_45b2b0(8, (int)g_004b6a6c, (int)depth);
        break;
    }

    prev = *ppPrev;
    if (prev != 0 && r->depth == prev->depth)
        r->pixelFormat = prev->pixelFormat;

    if (flags <= 8) {
        if (fn_462a20(ppPrev, r, width, height, flags) == 0) {
            fn_45ee00(r);
            return 0;
        }
        r->owned = 0;
    } else {
        r->pixels = fn_45ec10((int)flags, (int)(r->size * (unsigned int)r->height));
        r->owned = 1;
    }

    fn_45d8a0(r);
    g_00a86728++;
    return r;
}
