/*
 * src/g31/t_4785c0.c -- Clean C++ reconstruction of 0x004785c0 (1080 B code / 1088 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004785c0..0x00478a00 (TU 31, Libsys3D, GAME).
 * - Semantics: MeshObj::Create(Bmap *srcBmap, Rect *rect, unsigned int *src, int typeArg, int unused5) --
 *   copies and preprocesses a 256-entry 32-bit palette according to typeArg (0..3 / default alpha scan),
 *   converts it to 16-bit via fn_4780f0, allocates and locks the square destination Bmap via fn_45d6d0 /
 *   fn_45e770, blits the clamped [x0..x0+w-1] x [y0..y0+h-1] sub-rect into n x n 16-bit pixels, unlocks
 *   both bitmaps, frees the temporary palette, and registers this MeshObj in texture cache g_007af368
 *   via inlined Cache::add / CacheEntry::set_infos / CacheEntry::get_size.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

#pragma intrinsic(memcpy)

extern "C" {
extern const char g_004b6d40[];
extern const char g_004b6d58[];
extern const char g_004b6d78[];
extern const char g_004bdf40[];
extern int g_004b6ae0;
extern unsigned char g_00a86160[];

extern int __cdecl fn_45b2b0(int level, const char *msg);
extern struct Bmap *__fastcall fn_45d6d0(struct Bmap **ppPrev, int width, int height, int depth, int flags);
extern void *__fastcall fn_45e770(struct Bmap *bmap);
extern int __fastcall fn_45e7e0(struct Bmap *bmap);
extern void __fastcall fn_45ee00(void *ptr);
extern unsigned short *__fastcall fn_4780f0(unsigned int *pal, int mode);
extern int __fastcall fn_478550(int id, int *out4, int *out8, int *outC, int *out10, int *out14);
}

struct Bmap {
    int stride;             /* +0x00 */
    int width;              /* +0x04 */
    int height;             /* +0x08 */
    unsigned char *base;    /* +0x0c */
    char pad10[0x0c];
    int depth;              /* +0x1c */
    char pad20[0x0c];
    int pixelFormat;        /* +0x2c */
};

struct Rect {
    int left;               /* +0x00 */
    int top;                /* +0x04 */
    int right;              /* +0x08 */
    int bottom;             /* +0x0c */
    int count;              /* +0x10 */
};

struct MeshObj;

struct CacheEntry {
    int handle;
    int aux;
    int priority;
    int removed;
    int used;
    MeshObj *holder;
    int size;

    inline int get_size() { return size; }
    inline void set_infos(MeshObj *obj);
};

struct Cache {
    int useFreeList;
    int pad04[3];
    int mode;
    int pad14;
    CacheEntry entries[2000];
    int count;
    int total;

    inline int add(MeshObj *obj);
};

extern "C" Cache g_007af368;

struct MeshObj {
    char pad00[0x08];
    int idx;                /* +0x08 */
    Bmap *bmap;             /* +0x0c */
    char pad10[0x08];
    int hasAlpha;           /* +0x18 */
    int flag1c;             /* +0x1c */
    int type;               /* +0x20 */
    int current;            /* +0x24 */

    int t_4785c0(Bmap *srcBmap, Rect *rect, unsigned int *src, int typeArg, int unused5);
};

inline void CacheEntry::set_infos(MeshObj *obj)
{
    holder = obj;
    if (obj == 0) {
        fn_45b2b0(0, g_004b6d58);
    }
    Bmap *info = holder->bmap;
    if (info == 0) {
        fn_45b2b0(0, g_004b6d40);
    }
    int bytes = info->depth >> 3;
    bytes *= info->width;
    size = bytes * info->height;
}

inline int Cache::add(MeshObj *obj)
{
    int i = 0;
    if (count >= 1999) {
        fn_45b2b0(0, g_004b6d78);
    } else {
        while (!entries[i].removed) {
            i++;
        }
        entries[i].set_infos(obj);
        entries[i].removed = 0;
        entries[i].aux = entries[i].get_size();
        entries[i].handle = 0;
        count++;
    }
    return i;
}

int MeshObj::t_4785c0(Bmap *srcBmap, Rect *rect, unsigned int *src, int typeArg, int unused5)
{
    int n;
    int mode;
    unsigned short *p16;
    int outA, outB, outC, outD, outE;
    int w, h;
    int x0, y0;
    unsigned char *srcRow;
    unsigned int pal[256];
    int i;

    (void)unused5;

    if (srcBmap == 0) {
        fn_45b2b0(0, g_004bdf40);
    }
    n = rect->count;
    hasAlpha = 0;
    mode = 0x10;
    memcpy(pal, src, sizeof(pal));

    switch (typeArg) {
    case 0:
        mode = 0x4000;
        hasAlpha = 1;
        for (i = 0; i < 256; i++) {
            if (pal[i] & 0xFF000000u) {
                pal[i] = (pal[i] & 0xFFFFFFu) | 0x80000000u;
            }
        }
        break;
    case 1:
        mode = 8;
        hasAlpha = 1;
        for (i = 0; i < 256; i++) {
            if (((pal[i] & 0xFFu) | ((pal[i] >> 8) & 0xFFu) | ((pal[i] >> 16) & 0xFFu)) > 0x20u) {
                pal[i] |= 0xFF000000u;
            } else {
                pal[i] &= 0xFFFFFFu;
            }
        }
        break;
    case 2:
        mode = 0x4000;
        hasAlpha = 1;
        for (i = 0; i < 256; i++) {
            unsigned int c = pal[i];
            unsigned int m = c & 0xFFu;
            if (((c >> 8) & 0xFFu) > m) m = (c >> 8) & 0xFFu;
            if (((c >> 16) & 0xFFu) > m) m = (c >> 16) & 0xFFu;
            m += m;
            pal[i] = c & 0xFF000000u;
            if (m > 0xFFu) m = 0xFFu;
            pal[i] = (pal[i] & 0x00FFFFFFu) | (m << 24);
        }
        break;
    case 3:
        mode = 8;
        hasAlpha = 1;
        for (i = 0; i < 256; i++) {
            if (((pal[i] & 0xFFu) | ((pal[i] >> 8) & 0xFFu) | ((pal[i] >> 16) & 0xFFu)) > 0x20u) {
                pal[i] |= 0xFF000000u;
            } else {
                pal[i] &= 0xFFFFFFu;
            }
        }
        break;
    default:
        i = 0;
        while (i < 256) {
            if (hasAlpha) break;
            if ((pal[i] & 0xFF000000u) < 0xFF000000u) {
                mode = 0x4000;
                hasAlpha = 1;
            } else {
                i++;
            }
        }
        break;
    }

    p16 = fn_4780f0(pal, mode);
    if (p16 == 0) {
        return 0;
    }

    fn_478550(mode, &outA, &outB, &outC, &outD, &outE);

    x0 = rect->left;
    y0 = rect->top;
    w = rect->right - x0 + 1;
    h = rect->bottom - y0 + 1;

    bmap = fn_45d6d0((Bmap **)&g_00a86160, n, n, outA, g_004b6ae0);
    bmap->pixelFormat = mode;
    fn_45e770(bmap);
    fn_45e770(srcBmap);

    srcRow = srcBmap->base + y0 * srcBmap->stride + x0;

    for (int yy = 0; yy < n; yy++) {
        unsigned short *dp = (unsigned short *)(bmap->base + yy * bmap->stride);
        unsigned char *sp = srcRow;
        for (int xx = 0; xx < n; xx++) {
            *dp++ = p16[*sp];
            if (xx < w - 1) {
                sp++;
            }
        }
        if (yy < h - 1) {
            srcRow += srcBmap->stride;
        }
    }

    fn_45e7e0(srcBmap);
    fn_45e7e0(bmap);
    fn_45ee00(p16);

    flag1c = 0;
    current = -1;
    type = typeArg;
    idx = g_007af368.add(this);
    return 1;
}
