/*
 * src/g27/t_45da50.c -- reconstruction of PC.EXE 0x0045da50
 *
 * PORT NOTES:
 * - 8bpp Bresenham line rasterizer, sibling of the verified 16bpp t_45dc30
 *   and 32bpp t_45de10 line draws in the same TU.
 * - __fastcall: ECX = Surface *, EDX = x0; y0/x1/y1/color on the stack.
 * - fn_45d8c0 clips in place (the coordinate addresses escape), fn_45e770
 *   locks and fn_45e7e0 unlocks the surface.
 * - The shallow raster keeps step/error increments in a scratch array; the
 *   steep raster uses a BresInc descriptor plus a pitch local.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <windows.h>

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

void __fastcall t_45da50(Surface *s, int x0, int y0, int x1, int y1, unsigned int color)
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
        p = (unsigned char *)sp->bits + y0 * sp->pitch + x0;
        i = x0;
        if (i <= x1) {
            do {
                *p = color;
                if (d >= 0) {
                    p += shallow[0];
                    d += inc2;
                } else {
                    d += shallow[1];
                }
                i++;
                p++;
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
        br.step = (x1 > x0) ? 1 : -1;
        br.inc2 = dx * 2;
        d = br.inc2 - dy;
        br.inc1 = (dx - dy) * 2;
        p = (unsigned char *)sp->bits + y0 * sp->pitch + x0;
        pitch = sp->pitch;
        i = y0;
        if (i <= y1) {
            do {
                *p = color;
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
