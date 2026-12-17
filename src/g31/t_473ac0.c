/*
 * src/g31/t_473ac0.c -- Clean C reconstruction of 0x00473ac0 (2178 B code / 2192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00473ac0..0x00474350 (TU 31 / g31, GAME — closes 100% of TU 31).
 * - Semantics: Bitmap blitter converting 8-bit paletted or truecolor source into
 *   16/24/32-bit or 8-bit paletted destination (__fastcall: ecx=src, edx=dst;
 *   stack args x1, y1, x2, y2, xd, yd, mode; returns 1).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 2192/2192 B (2178 B code), differing=0, 33 relocs,
 *   0 /W3 /WX warnings, lawcheck --strict-code CLEAN, PLANT OK.
 */
#include <string.h>
#pragma intrinsic(memset)

typedef struct BmapInfo {
    int depth;
    int redShift;
    int redBits;
    int redMask;
    int blueShift;
    int blueBits;
    int blueMask;
    int greenShift;
    int greenBits;
    int greenMask;
    int alphaShift;
    int alphaBits;
    int alphaMask;
} BmapInfo;

typedef struct Bmap {
    int stride;              /* +0x00 */
    int field04;             /* +0x04 */
    int field08;             /* +0x08 */
    unsigned char *base;     /* +0x0c */
    int field10;             /* +0x10 */
    int field14;             /* +0x14 */
    unsigned char *palette;  /* +0x18 */
    int bpp;                 /* +0x1c */
    int field20;             /* +0x20 */
    int field24;             /* +0x24 */
    int field28;             /* +0x28 */
    int format;              /* +0x2c */
    int field30;             /* +0x30 */
    unsigned char *palette2; /* +0x34 */
} Bmap;

extern int g_007a0c18;
extern unsigned int g_00a81dc0[256];
extern unsigned char g_00a8616c[];
extern int g_00a86700;

extern Bmap *__fastcall fn_45e770(Bmap *self);
extern int __fastcall fn_45e7e0(Bmap *self);
extern void __fastcall fn_472450(BmapInfo *info, int format);
extern void __fastcall fn_4731b0(unsigned char *pal, BmapInfo *info, int format);
extern unsigned char __fastcall fn_473500(int r, int g, int b);
extern void __fastcall fn_473880(unsigned char *pal);
extern int __fastcall fn_474350(Bmap *a, Bmap *b, int x1, int y1, int x2, int y2, int xd, int yd, int mode);
extern int __fastcall fn_474660(Bmap *a, Bmap *b, int x1, int y1, int x2, int y2, int xd, int yd, int mode);

int __fastcall t_473ac0(Bmap *src, Bmap *dst, int x1, int y1, int x2, int y2, int xd, int yd, int mode)
{
    Bmap *s;
    int i;
    int width;
    int rows;
    unsigned char c;
    int height;
    unsigned char *sp;
    BmapInfo srcInfo;
    BmapInfo dstInfo;
    unsigned int cache[576];
    int col;
    unsigned char *dp;

    s = src;

    if (s->bpp >= 24 && g_00a86700 == 0) {
        if (dst->format == 4)
            return fn_474350(s, dst, x1, y1, x2, y2, xd, yd, mode);
        if (dst->format == 16)
            return fn_474660(s, dst, x1, y1, x2, y2, xd, yd, mode);
    }
    fn_472450(&dstInfo, dst->format);
    fn_472450(&srcInfo, s->format);
    width = x2 - x1 + 1;
    height = y2 - y1 + 1;
    if (s->format == 2) {
        int outBpp;
        unsigned char *pal;

        fn_45e770(s);
        fn_45e770(dst);
        sp = s->base + y1 * s->stride + srcInfo.depth * x1 / 8;
        dp = dst->base + yd * dst->stride + dstInfo.depth * xd / 8;
        pal = s->palette ? s->palette : s->palette2 ? s->palette2 + 12 : 0;
        fn_4731b0(pal, &dstInfo, s->format);
        outBpp = dstInfo.depth;
        if (mode == 0) {
            switch (outBpp) {
            case 16: {
                int half = width >> 1;
                int odd = width & 1;

                for (rows = 0; rows < height; rows++) {
                    unsigned int *d2 = (unsigned int *)dp;
                    unsigned char *s2 = sp;
                    for (i = 0; i < half; i++) {
                        unsigned int lo = g_00a81dc0[*s2++];
                        *d2++ = (g_00a81dc0[*s2++] << 16) | lo;
                    }
                    if (odd)
                        *(unsigned short *)d2 = (unsigned short)g_00a81dc0[*s2];
                    dp += dst->stride;
                    sp += s->stride;
                }
                break;
            }
            case 24: {
                rows = height;
                while (rows > 0) {
                    for (i = 0; i < width; i++) {
                        int v = (int)g_00a81dc0[sp[i]];
                        *(unsigned short *)(dp + i * 3) = (unsigned short)v;
                        dp[i * 3 + 2] = (unsigned char)(v >> 16);
                    }
                    dp += dst->stride;
                    sp += s->stride;
                    rows--;
                }
                break;
            }
            case 32: {
                rows = height;
                while (rows > 0) {
                    for (i = 0; i < width; i++)
                        ((unsigned int *)dp)[i] = g_00a81dc0[sp[i]];
                    dp += dst->stride;
                    sp += s->stride;
                    rows--;
                }
            }
            }
        } else {
            switch (outBpp) {
            case 16: {
                rows = height;
                if (rows > 0) do {
                    for (i = 0; i < width; i++) {
                        c = sp[i];
                        if (c)
                            ((unsigned short *)dp)[i] = (unsigned short)g_00a81dc0[c];
                    }
                    dp += dst->stride;
                    sp += s->stride;
                } while (--rows);
                break;
            }
            case 24: {
                rows = height;
                if (rows > 0) do {
                    for (i = 0; i < width; i++) {
                        c = sp[i];
                        if (c) {
                            int v = (int)g_00a81dc0[c];
                            *(unsigned short *)(dp + i * 3) = (unsigned short)v;
                            dp[i * 3 + 2] = (unsigned char)(v >> 16);
                        }
                    }
                    dp += dst->stride;
                    sp += s->stride;
                } while (--rows);
                break;
            }
            case 32: {
                if (height > 0) {
                    rows = height;
                    do {
                        for (i = 0; i < width; i++) {
                            c = sp[i];
                            if (c)
                                ((unsigned int *)dp)[i] = g_00a81dc0[c];
                        }
                        dp += dst->stride;
                        sp += s->stride;
                    } while (--rows);
                }
            }
            }
        }
        fn_45e7e0(s);
        fn_45e7e0(dst);
        return 1;
    } else if (dst->format == 2) {
        unsigned char *pal;

        fn_45e770(s);
        fn_45e770(dst);
        sp = s->base + y1 * s->stride + srcInfo.depth * x1 / 8;
        dp = dst->base + yd * dst->stride + dstInfo.depth * xd / 8;
        pal = g_00a8616c;
        if (dst->palette)
            pal = dst->palette;
        if (g_007a0c18 != (int)pal)
            fn_473880(pal);
        memset(cache, 0xff, sizeof(cache));
        if (height > 0) {
            rows = height;
            do {
                for (col = 0; col < width; col++) {
                    int pixel = *(int *)(sp + col * srcInfo.depth / 8);
                    int r, g, b;
                    unsigned int key;
                    unsigned int slot;
                    unsigned int entry;
                    int sh;

                    r = (pixel & srcInfo.redMask) >> srcInfo.redShift;
                    sh = 6 - srcInfo.redBits;
                    if (sh > 0) r <<= sh; else r >>= -sh;
                    g = (pixel & srcInfo.greenMask) >> srcInfo.greenShift;
                    sh = 6 - srcInfo.greenBits;
                    if (sh > 0) g <<= sh; else g >>= -sh;
                    b = (pixel & srcInfo.blueMask) >> srcInfo.blueShift;
                    sh = 6 - srcInfo.blueBits;
                    if (sh > 0) b <<= sh; else b >>= -sh;
                    key = (r << 16) | (g << 8) | b;
                    slot = (r + g) * 4 + b;
                    entry = cache[slot];
                    if ((entry & 0xffffff) == key) {
                        dp[col] = (unsigned char)(entry >> 24);
                    } else {
                        unsigned char v = fn_473500(r, g, b);
                        dp[col] = v;
                        cache[slot] = key | ((unsigned int)v << 24);
                    }
                }
                sp += s->stride;
                dp += dst->stride;
            } while (--rows);
        }
        fn_45e7e0(s);
        fn_45e7e0(dst);
        return 1;
    } else {
        unsigned short *d16;
        unsigned char *d24;
        unsigned int *d32;
        int n;

        fn_45e770(s);
        fn_45e770(dst);
        sp = s->base + y1 * s->stride + srcInfo.depth * x1 / 8;
        dp = dst->base + yd * dst->stride + dstInfo.depth * xd / 8;
        if (height > 0) {
            n = height;
            do {
                col = 0;
                if (width > 0) {
                    d16 = (unsigned short *)dp;
                    d24 = dp;
                    d32 = (unsigned int *)dp;
                    do {
                        int pixel = *(int *)(sp + col * srcInfo.depth / 8);
                        int r, g, b, a;
                        int sh;

                        r = (pixel & srcInfo.redMask) >> srcInfo.redShift;
                        sh = dstInfo.redBits - srcInfo.redBits;
                        if (sh > 0) r <<= sh; else r >>= -sh;
                        r <<= dstInfo.redShift;
                        g = (pixel & srcInfo.greenMask) >> srcInfo.greenShift;
                        sh = dstInfo.greenBits - srcInfo.greenBits;
                        if (sh > 0) g <<= sh; else g >>= -sh;
                        g <<= dstInfo.greenShift;
                        b = (pixel & srcInfo.blueMask) >> srcInfo.blueShift;
                        sh = dstInfo.blueBits - srcInfo.blueBits;
                        if (sh > 0) b <<= sh; else b >>= -sh;
                        b <<= dstInfo.blueShift;
                        if (dstInfo.alphaBits) {
                            int v;
                            if (srcInfo.alphaBits) {
                                v = (pixel & srcInfo.alphaMask) >> srcInfo.alphaShift;
                                sh = dstInfo.alphaBits - srcInfo.alphaBits;
                            } else {
                                v = 0xff;
                                sh = dstInfo.alphaBits - 8;
                            }
                            if (sh > 0) a = v << sh; else a = v >> -sh;
                            a <<= dstInfo.alphaShift;
                        } else {
                            a = 0;
                        }
                        switch (dstInfo.depth) {
                        case 16:
                            *d16 = (unsigned short)(a | b | g | r);
                            break;
                        case 24: {
                            int v = b | g | r;
                            *(unsigned short *)d24 = (unsigned short)v;
                            d24[2] = (unsigned char)(v >> 16);
                            break;
                        }
                        case 32:
                            a |= b; a |= g; a |= r;
                            *d32 = a;
                            break;
                        }
                        col++;
                        d32++;
                        d24 += 3;
                        d16++;
                    } while (col < width);
                }
                dp += dst->stride;
                sp += s->stride;
            } while (--n);
        }
    }
    fn_45e7e0(s);
    fn_45e7e0(dst);
    return 1;
}
