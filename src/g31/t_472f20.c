/*
 * probes/r_472f20/cand.c -- Clean C reconstruction of 0x00472f20 (461 B code / 464 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472f20 (TU 31, GAME).
 * - __fastcall, PixelFormat* in ecx. Returns a pixel format enum/flag value.
 * - Uses fn_472ef0 to count contiguous low-set bits in channel masks.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct PixelFormat {
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwFourCC;
    unsigned int dwRGBBitCount;
    unsigned int dwRBitMask;
    unsigned int dwGBitMask;
    unsigned int dwBBitMask;
    unsigned int dwRGBAlphaBitMask;
} PixelFormat;

extern int __fastcall fn_472ef0(unsigned int x);

int __fastcall t_472f20(PixelFormat *pf)
{
    int present;
    int red;
    int green;
    int blue;
    int alpha;
    int bits;

    if (pf->dwFlags & 0x20) {
        return 2;
    }
    if (pf->dwFlags & 0x8) {
        return 1;
    }
    if (pf->dwFlags & 0x40) {
        present = (pf->dwRBitMask < pf->dwBBitMask);
        red = fn_472ef0(pf->dwRBitMask);
        green = fn_472ef0(pf->dwGBitMask);
        blue = fn_472ef0(pf->dwBBitMask);

        if (pf->dwFlags & 1) {
            alpha = pf->dwRGBAlphaBitMask;
        } else {
            alpha = 0;
        }
        bits = pf->dwRGBBitCount;

        if (red == 5 && green == red && blue == red && bits == 16) {
            if (alpha == 0) {
                return present ? 0x100 : 4;
            }
            return present ? 0x200 : 8;
        }
        if (red == 4 && green == red && blue == red && bits == 16 && alpha == red) {
            return present ? 0x8000 : 0x4000;
        }
        if (red == 5 && green == 6 && blue == red && alpha == 0) {
            return present ? 0x400 : 0x10;
        }
        if (red == 8 && green == red && blue == red) {
            if (alpha == 0) {
                if (bits == 24) {
                    return present ? 0x800 : 0x20;
                }
                if (bits == 32) {
                    return present ? 0x2000 : 0x80;
                }
            } else {
                if (bits == 32) {
                    return present ? 0x1000 : 0x40;
                }
            }
        }
    }

    switch (bits) {
    case 8:
        return 2;
    case 16:
        return 4;
    case 24:
        return 0x20;
    case 32:
        return 0x80;
    default:
        return 0;
    }
}
