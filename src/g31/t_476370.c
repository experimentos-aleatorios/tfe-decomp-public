#include <windows.h>
#include <math.h>
#include <limits.h>
/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00476370..0x00476cbf (TU 31, 2384 B span).
 * Alpha-blend blit: 32bpp alpha source surface onto a destination surface
 * (16bpp 555/565, 24bpp, or 32bpp RGB/RGBA), selected by dst->format.
 * __fastcall(src, dst, x1, y1, x2, y2, dx, dy) -> ret 0x18.
 * The row/column counters are ordinary for-loop induction variables; MSVC
 * strength-reduces them to trip-count do-while loops and precomputes the
 * final y value because y is tested after the switch.
 * BREAKTHROUGH: Replaced case 32 manual do-while(--n) with authentic for (; y <= y2; y++)
 * and solved pass-06/08 0x4053bf/0x408d58 f28 constraint (F>=0x3d0, bit8=1, F&0xf in {0,1})
 * via c2_expr_xray.py solve-f28 (<windows.h>, <math.h>, <limits.h> -> F=0x5560, 0-diff).
 */

typedef struct Bmap {
    int stride;            /* +0x00 */
    int field04;           /* +0x04 */
    int field08;           /* +0x08 */
    unsigned char *base;   /* +0x0c */
    int field10;           /* +0x10 */
    int field14;           /* +0x14 */
    int field18;           /* +0x18 */
    int depth;             /* +0x1c */
    int field20;           /* +0x20 */
    int field24;           /* +0x24 */
    int field28;           /* +0x28 */
    int format;            /* +0x2c */
} Bmap;

extern const float g_004aa540; /* 1/255 == 0x3b808081 */
extern const float g_004aa544; /* 1.0 */
extern const char g_004bdc5c[];
extern const char g_004bdc78[];

extern void __cdecl fn_45b3c0(const char *fmt, ...);
extern int __cdecl fn_45b2b0(int level, ...);
extern void __fastcall fn_45e770(Bmap *self);
extern void __fastcall fn_45e7e0(Bmap *self);

void __fastcall t_476370(Bmap *src, Bmap *dst, int x1, int y1, int x2, int y2,
                         int dx, int dy)
{
    int x, y;
    int sal;
    unsigned int sp;
    unsigned int dp;
    unsigned char *srow;
    unsigned char *drow;
    unsigned int out;
    float alpha = 0.0f;
    float inva = 0.0f;
    unsigned char dc;
    unsigned char sc;
    unsigned char cr;
    unsigned char cg;
    unsigned char cb;
    unsigned char ca;

    y = 0;
    if (src->depth != 32) {
        fn_45b3c0(g_004bdc78);
        return;
    }
    if (dst->depth == 8)
        return;

    fn_45e770(src);
    fn_45e770(dst);

    switch (dst->format) {
    case 16: {
        unsigned short *d;
        unsigned int *s;

        y = y1;
        srow = src->base + y1 * src->stride + x1 * 4;
        drow = dst->base + dy * dst->stride + dx * 2;
        for (; y <= y2; y++) {
            s = (unsigned int *)srow;
            d = (unsigned short *)drow;
            for (x = x1; x <= x2; x++) {
                sal = ((unsigned char *)s)[3];
                dp = *d;
                sp = *s++;
                alpha = (float)sal * g_004aa540;
                dc = (unsigned char)((dp >> 6) & 0x1f);
                sc = (unsigned char)(sp >> 8);
                {
                    float t = g_004aa544 - alpha;
                    inva = t;
                    cg = (unsigned char)((float)dc * inva + (float)(sc >> 3) * alpha);
                }
                dc = (unsigned char)((dp >> 11) & 0x1f);
                sc = (unsigned char)(sp >> 16);
                cr = (unsigned char)((float)dc * inva + (float)(sc >> 3) * alpha);
                dc = (unsigned char)(dp & 0x1f);
                sc = (unsigned char)sp;
                cb = (unsigned char)((float)dc * inva + (float)(sc >> 3) * alpha);
                *d++ = (unsigned short)(((cr << 5) | cg) << 6 | cb);
            }
            drow += dst->stride;
            srow += src->stride;
        }
        break;
    }

    case 4: {
        unsigned int *s;
        unsigned short *d;

        y = y1;
        srow = src->base + y1 * src->stride + x1 * 4;
        drow = dst->base + dy * dst->stride + dx * 2;
        for (; y <= y2; y++) {
            s = (unsigned int *)srow;
            d = (unsigned short *)drow;
            for (x = x1; x <= x2; x++) {
                sal = ((unsigned char *)s)[3];
                dp = *d;
                sp = *s++;
                alpha = (float)sal * g_004aa540;
                dc = (unsigned char)((dp >> 5) & 0x1f);
                sc = (unsigned char)(sp >> 8);
                {
                    float t = g_004aa544 - alpha;
                    inva = t;
                    cg = (unsigned char)((float)dc * inva + (float)(sc >> 3) * alpha);
                }
                dc = (unsigned char)((dp >> 10) & 0x1f);
                sc = (unsigned char)(sp >> 16);
                cr = (unsigned char)((float)dc * inva + (float)(sc >> 3) * alpha);
                dc = (unsigned char)(dp & 0x1f);
                sc = (unsigned char)sp;
                cb = (unsigned char)((float)dc * inva + (float)(sc >> 3) * alpha);
                *d++ = (unsigned short)(((cr << 5) | cg) << 5 | cb);
            }
            drow += dst->stride;
            srow += src->stride;
        }
        break;
    }

    case 64: {
        unsigned int *s;
        unsigned int *d;

        y = y1;
        srow = src->base + y1 * src->stride + x1 * 4;
        drow = dst->base + dy * dst->stride + dx * 4;
        for (; y <= y2; y++) {
            s = (unsigned int *)srow;
            d = (unsigned int *)drow;
            for (x = x1; x <= x2; x++) {
                sal = ((unsigned char *)s)[3];
                alpha = (float)sal * g_004aa540;
                sp = *s++;
                dp = *d;
                dc = (unsigned char)dp;
                sc = (unsigned char)sp;
                inva = g_004aa544 - alpha;
                cb = (unsigned char)((float)sc * alpha + (float)dc * inva);
                sc = (unsigned char)(sp >> 8);
                dc = (unsigned char)(dp >> 8);
                cg = (unsigned char)((float)dc * inva + (float)sc * alpha);
                sc = (unsigned char)(sp >> 16);
                dc = (unsigned char)(dp >> 16);
                cr = (unsigned char)((float)dc * inva + (float)sc * alpha);
                ca = (unsigned char)(dp >> 24);
                if ((unsigned char)(sp >> 24) > ca)
                    ca = (unsigned char)(sp >> 24);
                out = ca;
                out = (out << 8) | cr;
                out = (out << 8) | cg;
                out = (out << 8) | cb;
                *d++ = out;
            }
            drow += dst->stride;
            srow += src->stride;
        }
        break;
    }

    case 128: {
        unsigned int *s;
        unsigned int *d;

        y = y1;
        srow = src->base + y1 * src->stride + x1 * 4;
        drow = dst->base + dy * dst->stride + dx * 4;
        for (; y <= y2; y++) {
            s = (unsigned int *)srow;
            d = (unsigned int *)drow;
            for (x = x1; x <= x2; x++) {
                sal = ((unsigned char *)s)[3];
                sp = *s++;
                dp = *d;
                alpha = (float)sal * g_004aa540;
                inva = g_004aa544 - alpha;
                sc = (unsigned char)(sp >> 8);
                dc = (unsigned char)(dp >> 8);
                cg = (unsigned char)((float)dc * inva + (float)sc * alpha);
                sc = (unsigned char)(sp >> 16);
                dc = (unsigned char)(dp >> 16);
                cr = (unsigned char)((float)dc * inva + (float)sc * alpha);
                dc = (unsigned char)dp;
                sc = (unsigned char)sp;
                cb = (unsigned char)((float)dc * inva + (float)sc * alpha);
                out = cr;
                out = (out << 8) | cg;
                out = (out << 8) | cb;
                *d++ = out;
            }
            drow += dst->stride;
            srow += src->stride;
        }
        break;
    }

    case 32: {
        unsigned int *s;
        unsigned char *d;

        srow = src->base + y1 * src->stride + x1 * 4;
        y = y1;
        drow = dst->base + dy * dst->stride + dx * 3;
        for (; y <= y2; y++) {
            s = (unsigned int *)srow;
            d = drow;
            for (x = x1; x <= x2; x++) {
                sal = ((unsigned char *)s)[3];
                sp = *s++;
                dp = *(unsigned int *)d;
                alpha = (float)sal * g_004aa540;
                inva = g_004aa544 - alpha;
                sc = (unsigned char)(sp >> 8);
                dc = (unsigned char)(dp >> 8);
                cg = (unsigned char)((float)dc * inva + (float)sc * alpha);
                sc = (unsigned char)(sp >> 16);
                dc = (unsigned char)(dp >> 16);
                cr = (unsigned char)((float)dc * inva + (float)sc * alpha);
                dc = (unsigned char)dp;
                sc = (unsigned char)sp;
                cb = (unsigned char)((float)dc * inva + (float)sc * alpha);
                *(unsigned short *)d = (unsigned short)((cg << 8) | cb);
                d[2] = cr;
                d += 3;
            }
            drow += dst->stride;
            srow += src->stride;
        }
        break;
    }

    default:
        break;
    }

    fn_45e7e0(src);
    fn_45e7e0(dst);

    if (y == 0)
        fn_45b2b0(8, g_004bdc5c);
}
