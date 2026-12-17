#include <string.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045e060 (TU 27, GAME).
 * - __fastcall (src in ECX, dst in EDX), 7 stack args, ret 0x1c.
 * - Blits (x1-x0+1) bytes per row for (y1-y0+1) rows from src to dst.
 *   key==0: memcpy path when neither 8bpp surface has an active clip region;
 *   otherwise byte-copy loop. key!=0: transparent copy skipping zero source bytes.
 * - Uses signed /8 for bpp->byte unit (cdq;and;add;sar).
 */
#pragma intrinsic(memcpy)

typedef unsigned char u8;

typedef struct ClipInfo {
    char pad[0x594];
    int active;
} ClipInfo;

typedef struct Surface {
    int stride;         /* +0x00 */
    int pad04[2];
    u8 *bits;           /* +0x0c */
    unsigned int depth; /* +0x10 */
    int pad14[2];
    int bpp;            /* +0x1c */
    int pad20[5];
    ClipInfo *clip;     /* +0x34 */
} Surface;

void __fastcall t_45e060(Surface *src, Surface *dst, int x0, int y0, int x1, int y1,
                         int dx, int dy, int key)
{
    int unit;
    u8 *s;
    u8 *d;
    int w;
    int x0u;
    u8 *sp;
    u8 *dp;

    unit = src->bpp / 8;
    x0u = unit * x0;
    s = src->stride * y0 + src->bits + x0u;
    d = unit * dx + dst->stride * dy + dst->bits;
    sp = s;
    dp = d;
    w = unit * (x1 + 1) - x0u;

    if (key == 0) {
        {
            unsigned int d5 = 5;

            if (src->depth <= d5) {
                if (((ClipInfo *)src->clip)->active)
                    goto bytecopy;
            }
            if (dst->depth <= d5) {
                if (((ClipInfo *)dst->clip)->active)
                    goto bytecopy;
            }
        }
        goto memcpy_path;

    bytecopy:
        {
            int row;

            for (row = y0; row < y1 + 1; row++) {
                if (w > 0) {
                    u8 *p;
                    u8 *q;
                    int n;

                    p = d;
                    q = s;
                    for (n = w; n > 0; n--) {
                        *p = *q;
                        p++;
                        q++;
                    }
                }
                s += src->stride;
                d += dst->stride;
            }
        }
        return;

    memcpy_path:
        {
            int rows;
            int row;

            row = y0;
            rows = y1 + 1;
            if (row < rows) {
                rows = rows - row;
                do {
                    memcpy(d, s, w);
                    s += src->stride;
                    d += dst->stride;
                    rows--;
                } while (rows);
            }
        }
        return;
    } else {
        int row;

        for (row = y0; row < y1 + 1; row++) {
            if (w > 0) {
                int n;

                n = w;
                do {
                    u8 c;

                    c = *sp;
                    if (c != 0) {
                        *dp = c;
                        dp++;
                        sp++;
                    } else {
                        sp++;
                        dp++;
                    }
                    n--;
                } while (n);
            }
            s += src->stride;
            d += dst->stride;
            sp = s;
            dp = d;
        }
    }
}
