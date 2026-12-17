/*
 * src/g27/t_4607f0.c -- Clean C++ reconstruction of 0x004607f0 (2184 B code / 2192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004607f0..0x00461080 (TU 27, Libsys3D, GAME).
 * - Semantics: TexObj::Create(SrcBmap *srcBmap, Rect *rect, unsigned int *srcPal,
 *   int mode, int unused5) -- copies and remaps the 256-entry palette according
 *   to `mode` (0 half-alpha, 1/3 normalized RGB or alpha threshold, 2 doubled
 *   max-channel alpha, default alpha scan), converts the palette via fn_460390,
 *   allocates a 0x38-byte Surface and backing storage via fn_462a20, blits the
 *   8-bit source bitmap into the 32/24/16-bpp surface, registers `this` in
 *   global texture cache `g_005db3f8` via `Cache::add(this)`, and frees the
 *   temporary converted palette table.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 * - Verification: screen.py PASS (2184/2192 B, 0 differing, 56 relocs),
 *   verify.py --plant PLANT OK, lawcheck --strict-code CLEAN, CL /W3 0 warnings.
 */

#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#pragma intrinsic(memcpy, memset)

struct Surface {
    int pitch;              /* +0x00 */
    int width;              /* +0x04 */
    int height;             /* +0x08 */
    unsigned char *pixels;  /* +0x0c */
    int pad10[3];
    int bpp;                /* +0x1c */
    int pad20[3];
    int field2c;            /* +0x2c */
    int pad30[2];
};

struct SrcBmap {
    int pitch;              /* +0x00 */
    int pad04[2];
    unsigned char *pixels;  /* +0x0c */
};

struct Rect {
    int left;               /* +0x00 */
    int top;                /* +0x04 */
    int right;              /* +0x08 */
    int bottom;             /* +0x0c */
    int extent;             /* +0x10 */
};

extern "C" {
extern int __cdecl fn_45b2b0(int a1, ...);
extern void * __fastcall fn_45e770(void *self);
extern int __fastcall fn_45e7e0(void *self);
extern void *__fastcall fn_45ec00(int size);
extern void __fastcall fn_45ee00(void *self);
extern void *__fastcall fn_460390(unsigned int *pal, int fmt);
extern int __fastcall fn_462a20(void *ctx, Surface *surf, int w, int h, int flag);
extern int __fastcall fn_464610(int key, int *o0, int *o1, int *o2, int *o3, int *o4);

extern const char g_004b6d40[];
extern const char g_004b6d58[];
extern const char g_004b6d78[];
extern const char g_004b6d88[];

extern void *g_005e96e8;
extern int g_005e9d94;
extern int g_005e9d98;
extern int g_005e9d9c;
extern int g_005e9dc8;
}

struct TexObj {
    int pad00[2];
    int slot;               /* +0x08 */
    Surface *surface;       /* +0x0c */
    int pad10;
    int fmt;                /* +0x14 */
    int flag;               /* +0x18 */
    int field1c;            /* +0x1c */
    int mode;               /* +0x20 */
    int field24;            /* +0x24 */

    int t_4607f0(SrcBmap *srcBmap, Rect *rect, unsigned int *srcPal, int mode, int unused5);
};

struct CacheEntry {
    int handle;
    int aux;
    int priority;
    int removed;
    int used;
    TexObj *holder;
    int size;

    inline int get_size() { return size; }
};

struct Cache {
    int useFreeList;
    int pad04[3];
    int mode;
    int pad14;
    CacheEntry entries[2000];
    int count;
    int total;

    inline int add(TexObj *obj) {
        int i = 0;
        if (count >= 1999) {
            fn_45b2b0(0, g_004b6d78);
        } else {
            while (!entries[i].removed)
                i++;
            entries[i].holder = obj;
            if (obj == 0)
                fn_45b2b0(0, g_004b6d58);
            Surface *surf = entries[i].holder->surface;
            if (surf == 0)
                fn_45b2b0(0, g_004b6d40);
            entries[i].size = (surf->bpp >> 3) * surf->width * surf->height;
            entries[i].removed = 0;
            entries[i].aux = entries[i].get_size();
            entries[i].handle = 0;
            count++;
        }
        return i;
    }
};

extern "C" Cache g_005db3f8;

int TexObj::t_4607f0(SrcBmap *srcBmap, Rect *rect, unsigned int *srcPal, int mode, int unused5)
{
    int left, top, width, height;
    int out0, out1, out2, out3, out4;
    void *palTable;
    int row, col;
    unsigned char *sp, *srcP;
    unsigned int pal[256];
    unsigned int *p;
    unsigned int v;
    int n, fmt, i;
    float fr, fg, fb, fmax;

    (void)unused5;

    if (srcBmap == 0)
        fn_45b2b0(0, g_004b6d88);

    n = rect->extent;
    fmt = g_005e9d9c;
    flag = 0;
    memcpy(pal, srcPal, 0x400);

    switch (mode) {
    case 0:
        if (fmt == 8 || fmt == 0x200)
            break;
        fmt = g_005e9d98;
        flag = 1;
        for (p = pal, i = 0x100; i != 0; i--, p++) {
            v = *p;
            if (v & 0xff000000)
                *p = (v & 0xffffff) | 0x80000000;
        }
        break;

    case 1:
        if (g_005e9dc8 != 0)
            break;
        fmt = g_005e9d98;
        flag = 1;
        if (fmt == 8 || fmt == 0x200) {
            for (p = pal, i = 0x100; i != 0; i--, p++) {
                v = *p;
                if (((v & 0xff) | ((v >> 8) & 0xff) | ((v >> 16) & 0xff)) > 0x20)
                    v |= 0xff000000;
                else
                    v &= 0xffffff;
                *p = v;
            }
        } else {
            for (p = pal, i = 0x100; i != 0; i--, p++) {
                v = *p;
                fr = (float)(v & 0xff);
                fg = (float)((v >> 8) & 0xff);
                fb = (float)((v >> 16) & 0xff);
                fmax = fr > fg ? fr : fg;
                if (fb > fmax)
                    fmax = fb;
                if (fmax > 8.0f) {
                    fr /= fmax;
                    fg /= fmax;
                    fb /= fmax;
                } else {
                    fmax = 0.0f;
                    fr = fg = fb = 0.0f;
                }
                *p = ((((unsigned char)(int)fmax << 8) | (unsigned char)(int)(fb * 255.0f)) << 8 |
                     (unsigned char)(int)(fg * 255.0f)) << 8 | (unsigned char)(int)(fr * 255.0f);
            }
        }
        break;

    case 2:
        fmt = g_005e9d98;
        flag = 1;
        for (p = pal, i = 0x100; i != 0; i--, p++) {
            unsigned int m, t;
            v = *p;
            m = v & 0xff;
            t = (unsigned char)(v >> 8);
            if (t > m)
                m = t;
            t = (unsigned char)(v >> 16);
            if (t > m)
                m = t;
            m += m;
            *p = v & 0xff000000;
            if (m > 0xff)
                m = 0xff;
            *p = (*p & 0xffffff) | (m << 24);
        }
        break;

    case 3:
        if (g_005e9dc8 != 0)
            break;
        fmt = g_005e9d98;
        flag = 1;
        if (fmt == 8 || fmt == 0x200) {
            for (p = pal, i = 0x100; i != 0; i--, p++) {
                unsigned int v2 = *p;
                if (((v2 & 0xff) | ((v2 >> 8) & 0xff) | ((v2 >> 16) & 0xff)) > 0x20)
                    v2 |= 0xff000000;
                else
                    v2 &= 0xffffff;
                *p = v2;
            }
        } else {
            for (p = pal, i = 0x100; i != 0; i--, p++) {
                v = *p;
                fr = (float)(v & 0xff);
                fg = (float)((v >> 8) & 0xff);
                fb = (float)((v >> 16) & 0xff);
                fmax = fr > fg ? fr : fg;
                if (fb > fmax)
                    fmax = fb;
                if (fmax > 8.0f) {
                    fr /= fmax;
                    fg /= fmax;
                    fb /= fmax;
                } else {
                    fmax = 0.0f;
                    fr = fg = fb = 0.0f;
                }
                *p = ((((unsigned char)(int)fmax << 8) | (unsigned char)(int)(fb * 255.0f)) << 8 |
                     (unsigned char)(int)(fg * 255.0f)) << 8 | (unsigned char)(int)(fr * 255.0f);
            }
        }
        break;

    default:
        i = 0;
        while (i < 0x100) {
            if (flag)
                break;
            if ((pal[i] & 0xff000000) < 0xff000000) {
                fmt = g_005e9d94;
                flag = 1;
            } else {
                i++;
            }
        }
        break;
    }

    this->fmt = fmt;
    palTable = fn_460390(pal, fmt);
    if (palTable == 0)
        return 0;

    left = rect->left;
    top = rect->top;
    width = rect->right - left + 1;
    height = rect->bottom - top + 1;
    fn_464610(fmt, &out0, &out1, &out2, &out3, &out4);

    surface = (Surface *)fn_45ec00(0x38);
    memset(surface, 0, 0x38);
    surface->field2c = fmt;
    surface->width = n;
    surface->height = n;
    surface->bpp = out0;
    if (fn_462a20(g_005e96e8, surface, surface->width, surface->height, 6) == 0)
        return 0;

    fn_45e770(surface);
    fn_45e770(srcBmap);

    srcP = srcBmap->pixels + srcBmap->pitch * top + left;

    switch (out0) {
    case 0x20:
        for (row = 0; row < n; row++) {
            Surface *s = surface;
            unsigned int *dst = (unsigned int *)(s->pixels + s->pitch * row);
            sp = srcP;
            for (col = 0; col < n; col++) {
                *dst++ = ((unsigned int *)palTable)[*sp];
                if (col < width - 1)
                    sp++;
            }
            if (row < height - 1)
                srcP += srcBmap->pitch;
        }
        break;

    case 0x18:
        for (row = 0; row < n; row++) {
            Surface *s = surface;
            unsigned char *dst = s->pixels + s->pitch * row;
            unsigned char *pal8 = (unsigned char *)palTable;
            sp = srcP;
            for (col = 0; col < n; col++) {
                *dst++ = pal8[*sp * 3];
                *dst++ = pal8[*sp * 3 + 1];
                *dst++ = pal8[*sp * 3 + 2];
                if (col < width - 1)
                    sp++;
            }
            if (row < height - 1)
                srcP += srcBmap->pitch;
        }
        break;

    case 0x10:
        for (row = 0; row < n; row++) {
            Surface *s = surface;
            unsigned short *dst = (unsigned short *)(s->pixels + s->pitch * row);
            sp = srcP;
            for (col = 0; col < n; col++) {
                *dst++ = ((unsigned short *)palTable)[*sp];
                if (col < width - 1)
                    sp++;
            }
            if (row < height - 1)
                srcP += srcBmap->pitch;
        }
        break;
    }

    fn_45e7e0(srcBmap);
    fn_45e7e0(surface);

    field1c = 0;
    field24 = -1;
    this->mode = mode;

    slot = g_005db3f8.add(this);

    fn_45ee00(palTable);
    return 1;
}
