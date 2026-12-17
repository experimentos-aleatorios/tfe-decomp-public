/*
 * src/g26/t_4546f0.c -- Clean C reconstruction of 0x004546f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004546f0..0x00454a00 (779 B code / 784 B span, TU 26, GAME).
 * - Semantics: Uploads a PSX-VRAM texture rectangle (x, y, width, height, bpp, src)
 *   into the cached 256x256 texture-page Raster slot `ctx[idx]` where
 *   `idx = ((x >> 2) | (y & ~0xf0)) >> 4`. On cache miss, allocates either a HW
 *   surface via fn_45ec00(0x38) + fn_462a20 when g_005ea754->mode == 2 &&
 *   g_005e8edc == 1, or a SW raster via fn_45d6d0. Locks via fn_45e770, copies
 *   pixels as packed 4bpp (obj->depth == 4), nibble-expanded 4bpp (bpp == 4), or
 *   8bpp (bpp == 8) (logging "Format de texture non reconnu" otherwise), unlocks
 *   via fn_45e7e0, then uploads to HW via fn_4616a0 or marks SW dirty via fn_45f7b0.
 * - ABI: `__thiscall`-shaped (ECX = TexPageSlot *ctx, EDX unused, 7 stack args,
 *   ret 0x1c); represented under /Gr /c as `__fastcall` with unused EDX slot.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#pragma intrinsic(memset)

typedef struct Raster {
    int pitch;              /* +0x00 */
    int width;              /* +0x04 */
    int height;             /* +0x08 */
    unsigned char *pixels;  /* +0x0c */
    int pad10;              /* +0x10 */
    int pad14;              /* +0x14 */
    int pad18;              /* +0x18 */
    int depth;              /* +0x1c */
    int pad20;              /* +0x20 */
    int pad24;              /* +0x24 */
    int pad28;              /* +0x28 */
    int pixelFormat;        /* +0x2c */
    int pad30;              /* +0x30 */
    int pad34;              /* +0x34 */
} Raster;

typedef struct TexPageSlot {
    Raster *tex;            /* +0x00 */
    int pad4;               /* +0x04 */
    int pad8;               /* +0x08 */
} TexPageSlot;

typedef struct GfxDriver {
    int mode;               /* +0x00 */
} GfxDriver;

extern int g_004b6ae0;
extern const char g_004b5c94[];
extern int g_005e8edc;
extern void *g_005e96e8;
extern int g_005e9da0;
extern GfxDriver *g_005ea754;
extern unsigned char g_00a86160[];

int __cdecl fn_45b2b0(int level, const char *msg, ...);
Raster *__fastcall fn_45d6d0(unsigned char *list, int width, int height,
                             unsigned int depth, int flags);
void __fastcall fn_45e770(Raster *obj);
void __fastcall fn_45e7e0(Raster *obj);
Raster *__fastcall fn_45ec00(int size);
void __fastcall fn_45f7b0(TexPageSlot *slot, int idx, int left, int top,
                          int width, int height);
void __fastcall fn_4616a0(Raster *obj, unsigned int idx, int left, int top,
                          int width, int height);
int __fastcall fn_462a20(void *dev, Raster *obj, int width, int height,
                         int mode);

int __fastcall t_4546f0(TexPageSlot *ctx, int unused, int width, int height,
                        int bpp, unsigned char *src, int x, int y, int extra)
{
    int uploaded = 0;
    int idx = ((x >> 2) | (y & ~0xf0)) >> 4;
    TexPageSlot *slot = &ctx[idx];
    Raster *obj = slot->tex;
    int rows, i, left, top;
    unsigned char *dst;

    (void)unused;
    (void)extra;

    if (obj == 0) {
        Raster *tex;
        if (g_005ea754->mode == 2 && g_005e8edc == 1) {
            tex = fn_45ec00(sizeof(Raster));
            memset(tex, 0, sizeof(Raster));
            tex->pixelFormat = g_005e9da0;
            tex->width = 0x100;
            tex->height = 0x100;
            if (g_005e9da0 == 1)
                tex->depth = 4;
            else
                tex->depth = 8;
            if (fn_462a20(g_005e96e8, tex, 0x100, 0x100, 6) == 0)
                return 0;
        } else {
            tex = fn_45d6d0(g_00a86160, 0x100, 0x100, 8, g_004b6ae0);
        }
        slot->tex = tex;
        obj = tex;
    }

    fn_45e770(obj);

    if (obj->depth == 4) {
        unsigned char *s = src;
        x = (x % 64) * 2;
        y = y % 256;
        top = y;
        left = x * 2;
        dst = obj->pixels + y * obj->pitch + x;
        for (rows = height; rows > 0; rows--) {
            for (i = 0; i < (width >> 1); i++)
                dst[i] = *s++;
            dst += obj->pitch;
        }
    } else if (bpp != 4) {
        if (bpp != 8) {
            fn_45b2b0(1, g_004b5c94);
        } else {
            unsigned char *s;
            x = (x % 128) * 2;
            y = y % 256;
            top = y;
            left = x * 2;
            dst = obj->pixels + y * obj->pitch + x;
            s = src;
            for (rows = height; rows > 0; rows--) {
                for (i = 0; i < width; i += 2)
                    dst[i] = *s++;
                dst += obj->pitch;
            }
        }
    } else {
        unsigned char *s;
        x = (x % 64) * 4;
        left = x;
        y = y % 256;
        top = y;
        dst = obj->pixels + y * obj->pitch + x;
        s = src;
        for (rows = height; rows > 0; rows--) {
            for (i = 0; i < width; i += 2) {
                unsigned char b = *s++;
                dst[i + 1] = b >> 4;
                dst[i] = b & 0xf;
            }
            dst += obj->pitch;
        }
    }

    fn_45e7e0(obj);

    if (g_005ea754->mode == 2 && g_005e8edc == 1) {
        fn_4616a0(obj, idx, left, top, width, height);
        uploaded = 1;
    }

    if (uploaded == 0)
        fn_45f7b0(slot, idx, x, y, width, height);

    return idx;
}
