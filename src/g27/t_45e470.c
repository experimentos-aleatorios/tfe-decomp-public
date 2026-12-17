/*
 * probes/r_45e470/READABLE.c -- Clean C reconstruction of 0x0045e470 (757 B code / 768 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045e470..0x0045e770 (TU 27, GAME).
 * - Semantics: Filled rectangle draw on a software/DirectDraw Surface (8/16/24/32 bpp).
 *   Replicates color for 8/16 bpp, clips & normalizes (x1,y1)-(x2,y2) to surface bounds,
 *   tries hardware blitter fn_4633f0 first, otherwise locks via fn_45e770, fills scanlines
 *   per bpp (memset for 8 bpp; word/24-bit/dword loops for 16/24/32 bpp), and unlocks via
 *   fn_45e7e0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 768/768 B (757 B code), 0 differing bytes, 13 relocs exact,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <windows.h>
#include <dsound.h>
#include <string.h>
#pragma intrinsic(memset)

typedef struct Surface {
    int pitch;              /* +0x00 */
    int width;              /* +0x04 */
    int height;             /* +0x08 */
    unsigned char *pixels;  /* +0x0c */
    unsigned int field_10;  /* +0x10 */
    int field_14;           /* +0x14 */
    int field_18;           /* +0x18 */
    int bpp;                /* +0x1c */
} Surface;

extern void __fastcall fn_45e770(Surface *s);
extern void __fastcall fn_45e7e0(Surface *s);
extern int __fastcall fn_4633f0(Surface *self, int x1, int y1, int x2, int y2, unsigned int color);

void __fastcall t_45e470(Surface *s, int x1, int y1, int x2, int y2, unsigned int color)
{
    int bytesPerPixel;
    unsigned char *ptr;
    unsigned char *p;
    int byteWidth;
    int y;
    int x;

    if (s == 0) {
        return;
    }

    bytesPerPixel = s->bpp / 8;
    switch (bytesPerPixel) {
    case 1:
        {
            unsigned int c = color & 0xff;
            color = (((((c << 8) + c) << 8) + c) << 8) + c;
        }
        break;
    case 2:
        {
            unsigned int c = color & 0xffff;
            color = (c << 16) + c;
        }
        break;
    }

    if (x1 < 0 && x2 < 0) {
        return;
    }
    if (y1 < 0 && y2 < 0) {
        return;
    }
    if (x1 >= s->width && x2 >= s->width) {
        return;
    }
    if (y1 >= s->height && y2 >= s->height) {
        return;
    }

    if (x1 >= s->width) {
        x1 = s->width - 1;
    }
    if (y1 >= s->height) {
        y1 = s->height - 1;
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (y1 < 0) {
        y1 = 0;
    }
    if (x2 >= s->width) {
        x2 = s->width - 1;
    }
    if (y2 >= s->height) {
        y2 = s->height - 1;
    }
    if (x2 < 0) {
        x2 = 0;
    }
    if (y2 < 0) {
        y2 = 0;
    }

    if (x1 > x2) {
        int tmp = x1;
        x1 = x2;
        x2 = tmp;
    }
    if (y1 > y2) {
        int tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    if (fn_4633f0(s, x1, y1, x2, y2, color) != 0) {
        return;
    }

    fn_45e770(s);

    ptr = s->pixels + (x1 * s->bpp) / 8 + y1 * s->pitch;
    byteWidth = (x2 - x1 + 1) * bytesPerPixel;

    switch (s->bpp) {
    case 8:
        for (y = y1; y <= y2; y++) {
            memset(ptr, color, byteWidth);
            ptr += s->pitch;
        }
        break;
    case 16:
        p = ptr;
        for (y = y1; y <= y2; y++) {
            for (x = x1; x <= x2; x++) {
                *(unsigned short *)p = (unsigned short)color;
                p += bytesPerPixel;
            }
            ptr += s->pitch;
            p = ptr;
        }
        break;
    case 24:
        p = ptr;
        for (y = y1; y <= y2; y++) {
            for (x = x1; x <= x2; x++) {
                *(unsigned short *)p = (unsigned short)color;
                p[2] = (unsigned char)(color >> 16);
                p += bytesPerPixel;
            }
            ptr += s->pitch;
            p = ptr;
        }
        break;
    case 32:
        p = ptr;
        for (y = y1; y <= y2; y++) {
            for (x = x1; x <= x2; x++) {
                *(unsigned int *)p = color;
                p += bytesPerPixel;
            }
            ptr += s->pitch;
            p = ptr;
        }
        break;
    }

    fn_45e7e0(s);
}
