#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <windows.h>
/*
 * Bresenham line drawing onto a software surface.
 *
 * PORT NOTES:
 * - __fastcall with ECX=surface, EDX=color, four stack coordinates.
 * - The local scope is arranged to hold the original coordinates while the
 *   clipping helpers receive pointers to the mutable copies.
 * - A single scratch slot plus the two pointer spills occupies the 0x14-byte
 *   frame observed in the target.
 */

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

void __fastcall t_45de10(Surface *s, int x0, int y0, int x1, int y1, unsigned int color)
{
    Surface *sp;
    int dx;
    int dy;
    int d;
    int inc1;
    int inc2;
    int stepx;
    int i;
    int t;
    int inc1b;
    int sx;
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
        p = (unsigned char *)sp->bits + y0 * sp->pitch + x0 * 4;
        i = x0;
        if (i <= x1) {
            do {
                *(unsigned int *)p = color;
                if (d >= 0) {
                    p += shallow[0];
                    d += inc2;
                } else {
                    d += shallow[1];
                }
                i++;
                p += 4;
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
        br.step = (x1 > x0) ? 4 : -4;
        br.inc2 = dx * 2;
        d = br.inc2 - dy;
        br.inc1 = (dx - dy) * 2;
        p = (unsigned char *)sp->bits + y0 * sp->pitch + x0 * 4;
        pitch = sp->pitch;
        i = y0;
        if (i <= y1) {
            do {
                *(unsigned int *)p = color;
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
