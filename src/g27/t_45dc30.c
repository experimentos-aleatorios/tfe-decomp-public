#include <math.h>
/* PORT NOTES
 * t_45dc30: 16bpp Bresenham line draw onto a software surface, mirroring the
 * verified 32bpp sibling t_45de10.  __fastcall: ECX=surface, EDX=x0; four
 * stack arguments (y0, x1, y1, color).  The 0x14 frame holds the two spilled
 * registers plus the shallow[]/BresInc scratch area shared by both rasters.
 * Deep pixels step by bytes, so the fb pointer is a byte pointer cast at the
 * store; the shallow step is a signed pitch while the steep step is +-2.
 */
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct Surface {
    int pitch;
    int width;
    int height;
    void *bits;
} Surface;

extern int __fastcall fn_45d8c0(Surface *s, int *x0, int *y0, int *x1, int *y1);
extern void __fastcall fn_45e470(Surface *s, int x0, int y0, int x1, int y1, unsigned int color);
extern void __fastcall fn_45e770(Surface *s);
extern void __fastcall fn_45e7e0(Surface *s);

void __fastcall t_45dc30(Surface *s, int x0, int y0, int x1, int y1, unsigned int color)
{
    Surface *sp;
    int dx;
    int dy;
    int d;
    int inc2;
    int i;
    int t;
    unsigned char *p;
    int shallow[3];

    sp = s;
    if (y0 == y1 || x0 == x1) {
        fn_45e470(sp, x0, y0, x1, y1, color);
        return;
    }
    if (!fn_45d8c0(sp, &x0, &y0, &x1, &y1))
        return;

    fn_45e770(sp);

    dx = x1 - x0;
    dy = y1 - y0;
    if (dy < 0)
        dy = -dy;
    if (dx < 0)
        dx = -dx;

    if (dy < dx) {
        if (x0 > x1) {
            t = x1;
            x1 = x0;
            x0 = t;
            t = y1;
            y1 = y0;
            y0 = t;
        }
        dx = x1 - x0;
        dy = y1 - y0;
        if (dy < 0)
            dy = -dy;
        if (y1 > y0)
            shallow[0] = sp->pitch;
        else
            shallow[0] = -sp->pitch;
        shallow[1] = dy * 2;
        d = shallow[1] - dx;
        inc2 = (dy - dx) * 2;
        p = (unsigned char *)sp->bits + y0 * sp->pitch + x0 * 2;
        i = x0;
        if (i <= x1) {
            do {
                *(unsigned short *)p = color;
                if (d >= 0) {
                    p += shallow[0];
                    d += inc2;
                } else {
                    d += shallow[1];
                }
                i++;
                p += 2;
            } while (i <= x1);
        }
    } else {
        int pitch;
        struct BresInc { int inc1; int step; int inc2; };
        struct BresInc br;
        if (y0 > y1) {
            t = x1;
            x1 = x0;
            x0 = t;
            t = y1;
            y1 = y0;
            y0 = t;
        }
        dx = x1 - x0;
        dy = y1 - y0;
        if (dx < 0)
            dx = -dx;
        br.step = (x1 > x0) ? 2 : -2;
        br.inc2 = dx * 2;
        d = br.inc2 - dy;
        br.inc1 = (dx - dy) * 2;
        p = (unsigned char *)sp->bits + y0 * sp->pitch + x0 * 2;
        pitch = sp->pitch;
        i = y0;
        if (i <= y1) {
            do {
                *(unsigned short *)p = color;
                if (d >= 0) {
                    p += br.step;
                    d += br.inc1;
                } else {
                    d += br.inc2;
                }
                i++;
                p += pitch;
            } while (i <= y1);
        }
    }
    fn_45e7e0(sp);
}
