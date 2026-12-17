/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472450..0x00472700 (687 B code / 688 B span, GAME).
 * - Decodes pixel format bitmask into BmapInfo depth, RGBA masks, shifts, and bit counts.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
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

extern const char g_004bc514[];
extern void __cdecl fn_49c8f0(char *dst, const char *fmt, int value);
extern int __cdecl fn_45b2b0(int code, char *msg);

void __fastcall t_472450(BmapInfo *info, int format)
{
    char msg[256];
    unsigned int mask;
    int tmp;
    int swapped;
    int zero;

    zero = 0;
    swapped = 0;
    memset(info, 0, 0x34);

    switch (format) {
    case 2:
        info->depth = 8;
        return;
    case 256:
        swapped = 1;
    case 4:
        info->depth = 16;
        info->redMask = 0x7C00;
        info->greenMask = 0x03E0;
        info->blueMask = 0x001F;
        break;
    case 512:
        swapped = 1;
    case 8:
        info->depth = 16;
        info->redMask = 0x7C00;
        info->greenMask = 0x03E0;
        info->blueMask = 0x001F;
        info->alphaMask = 0x8000;
        break;
    case 1024:
        swapped = 1;
    case 16:
        info->depth = 16;
        info->redMask = 0xF800;
        info->greenMask = 0x07E0;
        info->blueMask = 0x001F;
        break;
    case 2048:
        swapped = 1;
    case 32:
        info->depth = 24;
        info->redMask = 0xFF0000;
        info->greenMask = 0x00FF00;
        info->blueMask = 0x0000FF;
        break;
    case 4096:
        swapped = 1;
    case 64:
        info->depth = 32;
        info->redMask = 0xFF0000;
        info->greenMask = 0x00FF00;
        info->blueMask = 0x0000FF;
        info->alphaMask = 0xFF000000;
        break;
    case 8192:
        swapped = 1;
    case 128:
        info->depth = 32;
        info->redMask = 0xFF0000;
        info->greenMask = 0x00FF00;
        info->blueMask = 0x0000FF;
        break;
    case 32768:
        swapped = 1;
    case 16384:
        info->depth = 16;
        info->redMask = 0x0F00;
        info->greenMask = 0x00F0;
        info->blueMask = 0x000F;
        info->alphaMask = 0xF000;
        break;
    default:
        fn_49c8f0(msg, g_004bc514, format);
        fn_45b2b0(8, msg);
        break;
    }

    if (swapped != zero) {
        tmp = info->redMask;
        mask = info->blueMask;
        info->redMask = mask;
        info->blueMask = tmp;
    }

    mask = info->redMask;
    info->redShift = zero;
    if ((mask & 1) == 0) {
        do {
            info->redShift++;
            mask >>= 1;
        } while ((mask & 1) == 0);
    }
    info->redBits = zero;
    if (mask & 1) {
        do {
            ++info->redBits;
            mask >>= 1;
        } while (mask & 1);
    }

    mask = info->greenMask;
    info->greenShift = zero;
    if ((mask & 1) == 0) {
        do {
            info->greenShift++;
            mask >>= 1;
        } while ((mask & 1) == 0);
    }
    info->greenBits = zero;
    if (mask & 1) {
        do {
            ++info->greenBits;
            mask >>= 1;
        } while (mask & 1);
    }

    mask = info->blueMask;
    info->blueShift = zero;
    if ((mask & 1) == 0) {
        do {
            info->blueShift++;
            mask >>= 1;
        } while ((mask & 1) == 0);
    }
    info->blueBits = zero;
    if (mask & 1) {
        do {
            ++info->blueBits;
            mask >>= 1;
        } while (mask & 1);
    }

    mask = info->alphaMask;
    if (mask != zero) {
        info->alphaShift = zero;
        if ((mask & 1) == 0) {
            do {
                info->alphaShift++;
                mask >>= 1;
            } while ((mask & 1) == 0);
        }
        info->alphaBits = zero;
        if (mask & 1) {
            do {
                ++info->alphaBits;
                mask >>= 1;
            } while (mask & 1);
        }
    }
}
