/*
 * src/g31/t_476ed0.c -- Clean C++ reconstruction of 0x00476ed0 (1232 B / 1232 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00476ed0..0x004773a0 (TU 31, Libsys3D, GAME).
 * - Semantics: GlideTexObj::CreateFromCanvas(Canvas *src, Rect *rect,
 *   unsigned int *pal, int mode, int post) -- allocates a square 32-bit
 *   scratch Raster via fn_45d6d0, builds a 16-entry palette LUT according to
 *   `mode` (-1 passthrough, 0 half-alpha, 1 normalized RGB + inverted max
 *   alpha, 2 doubled max alpha, 3 normalized RGB + half-max alpha), blits the
 *   source rect into the Raster while detecting non-zero alpha (pixelFormat
 *   0x2000 -> 0x1000), updates this->field_10..field_20, and either uploads
 *   via this->fn_4773a0(obj) (when post == 0) or blits via fn_45e1f0 before
 *   unlocking and freeing the scratch Raster.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 * - Verification: screen.py PASS (1232/1232 B, 0 differing, 37 relocs),
 *   verify.py --plant PLANT OK, lawcheck --strict-code CLEAN, CL /W3 0 warnings.
 */

#include <stdlib.h>
#include <string.h>

struct Raster {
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
};

struct Canvas {
    int stride;
    int field_04;
    int field_08;
    unsigned char *pixels;
};

struct Rect {
    int left;
    int top;
    int right;
    int bottom;
    int field_10;
};

extern "C" {
extern unsigned char g_00a86160[];
extern int g_006aebe8, g_006aebf0, g_00a866c8;

extern void * __fastcall fn_45e770(void *obj);
extern Raster * __fastcall fn_45d6d0(Raster **ppPrev, int width, int height, unsigned int depth, unsigned int flags);
extern void __fastcall fn_45e1f0(Raster *obj, int code, int a, int b, int c, int d, int e, int f, int g);
extern int __fastcall fn_45e7e0(void *obj);
extern void __fastcall fn_45d840(Raster *obj);
}

struct GlideTexObj {
    char pad0[0x10];
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;

    int fn_4773a0(Raster *obj);
    int t_476ed0(Canvas *src, Rect *rect, unsigned int *pal, int mode, int post);
};

int GlideTexObj::t_476ed0(Canvas *src, Rect *rect, unsigned int *pal, int mode, int post)
{
    unsigned int lut[16];
    unsigned char b28, b1c, b18;
    int n;
    Raster *obj;
    int i;
    float fr, fg, fb, fmax;
    int v;

    fn_45e770(src);
    obj = fn_45d6d0((Raster **)g_00a86160, rect->field_10, rect->field_10, 0x20, 8);
    fn_45e770(obj);

    i = 0;
    n = 16;
    do {
        int c = pal[i];

        b28 = (unsigned char)((unsigned int)c >> 24);
        b1c = (unsigned char)(c >> 16);
        b18 = (unsigned char)(c >> 8);
        if (mode == -1) {
            lut[i] = ((unsigned int)b28 << 24) | ((unsigned int)b1c << 16)
                   | ((unsigned int)b18 << 8) | (c & 0xff);
        } else switch (mode) {
        case 0: {
            v = (b28 >> 1) ^ 0xffffff80;
            v = (v << 8) | b1c;
            v = (v << 8) | b18;
            lut[i] = (v << 8) | (c & 0xff);
            break;
        }
        case 1: {
            float fr, fg, fb, fmax;
            fr = (float)b1c;
            fg = (float)b18;
            fb = (float)(unsigned char)c;
            fmax = fr > fg ? fr : fg;
            if (fb > fmax) fmax = fb;
            if (fmax > 8.0f) {
                fr /= fmax;
                fg /= fmax;
                fb /= fmax;
            } else {
                fr = fg = fb = fmax = 0.0f;
            }
            lut[i] = ((unsigned int)(unsigned char)~(int)fmax << 24)
                   | ((unsigned int)(unsigned char)(int)(fr * 255.0f) << 16)
                   | ((unsigned int)(unsigned char)(int)(fg * 255.0f) << 8)
                   | (unsigned int)(unsigned char)(int)(fb * 255.0f);
            break;
        }
        case 2: {
            float fr, fg, fb, fmin;
            fr = (float)b1c;
            fg = (float)b18;
            fb = (float)(unsigned char)c;
            fmin = fr > fg ? fr : fg;
            if (fb > fmin) fmin = fb;
            fmin += fmin;
            if (fmin > 255.0f) fmin = 255.0f;
            lut[i] = (unsigned int)(unsigned char)~(int)fmin << 24;
            break;
        }
        case 3: {
            fr = (float)b1c;
            fg = (float)b18;
            fb = (float)(unsigned char)c;
            fmax = fr > fg ? fr : fg;
            if (fb > fmax) fmax = fb;
            if (fmax > 8.0f) {
                fr /= fmax;
                fg /= fmax;
                fb /= fmax;
            } else {
                fmax = fr = fg = fb = 0.0f;
            }
            lut[i] = ((unsigned int)(unsigned char)~(int)(fmax * 0.5f) << 24)
                   | ((unsigned int)(unsigned char)(int)(fr * 255.0f) << 16)
                   | ((unsigned int)(unsigned char)(int)(fg * 255.0f) << 8)
                   | (unsigned int)(unsigned char)(int)(fb * 255.0f);
            break;
        }
        default:
            break;
        }
        i++;
    } while (--n);

    obj->pixelFormat = 0x2000;
    {
        int left = rect->left;
        int top = rect->top;
        int width = rect->right - left + 1;
        int height = rect->bottom - top + 1;
        unsigned char *sp = src->pixels + top * src->stride + left;
        unsigned char *dp = (unsigned char *)obj->pixels;

        while (height > 0) {
            int j;

            for (j = 0; j < width; j++) {
                unsigned int color = lut[sp[j]];

                if (color & 0xff000000)
                    obj->pixelFormat = 0x1000;
                ((unsigned int *)dp)[j] = color;
            }
            sp += src->stride;
            dp += (obj->size >> 2) * 4;
            height--;
        }
    }

    field_10 = obj->pixelFormat;
    field_14 = 0;
    if (field_10 == 0x1000 || field_10 == 0x40
        || field_10 == 0x8000 || field_10 == 0x4000
        || field_10 == 0x200 || field_10 == 8)
        field_14 = 1;

    if (post == 0) {
        field_18 = 0;
        field_20 = -1;
        field_1c = mode;
        fn_4773a0(obj);
    } else if (g_00a866c8 != 0 && g_006aebf0 == 0) {
        fn_45e1f0(obj, g_006aebe8, 0, 0, obj->width - 1, obj->height - 1, 0, 0, 0);
    }
    fn_45e7e0(obj);
    fn_45e7e0(src);
    fn_45d840(obj);
    return 1;
}
