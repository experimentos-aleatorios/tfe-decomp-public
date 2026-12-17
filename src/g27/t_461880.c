/* PORT NOTES:
 * src/g27/t_461880.c -- clean C reconstruction of 0x00461880 (TU 27, GAME).
 * Palette remap of a screen rectangle: clamp the rectangle to the screen,
 * read 16 palette entries from the DirectDraw palette, pick the entry closest
 * to entry 0 by per-channel |difference|, rewrite the pixels (nibble-wise for
 * 4bpp screens), clear entry 0, optionally halve-invert entries 1..15 and
 * write the palette back.
 *
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <stdlib.h>

#pragma intrinsic(abs)

typedef struct TextureEntry {
    void *texture;
    int unknown;
} TextureEntry;

typedef struct PalEntry {
    unsigned char peRed;
    unsigned char peGreen;
    unsigned char peBlue;
    unsigned char peFlags;
} PalEntry;

typedef struct PalVtbl {
    void *p00;
    void *p04;
    void *p08;
    void *p0c;
    int (__stdcall *GetEntries)(void *self, int flags, int base, int count, PalEntry *entries);
    void *p14;
    int (__stdcall *SetEntries)(void *self, int flags, int base, int count, PalEntry *entries);
} PalVtbl;

typedef struct Palette {
    PalVtbl *vtbl;
} Palette;

typedef struct Screen {
    int stride;
    int width;
    int height;
    unsigned char *pixels;
    unsigned int field_10;
    unsigned char pad14[0x08];
    int format;
} Screen;

typedef struct TileBlock {
    int state;
    int handle;
    int tiles[8192];
    int flag;
    int mainHandle;
    unsigned char pad1[0x40];
    int subHandles[0x2000];
    void *data;
} TileBlock;

extern TileBlock *g_005db3f0;
extern int g_004d0560[];
extern TextureEntry g_004c6920[];
extern const char g_004b6e20[];

extern int __cdecl fn_45b2b0(int a1, ...);
extern void __fastcall fn_45e770(Screen *self);
extern int __fastcall fn_45e7e0(Screen *self);

void __fastcall t_461880(int idx, int palIdx, int x0, int y0, int x1, int y1, int invertFlag)
{
    PalEntry entries[16];
    Palette *pal;
    int format;
    Screen *scr;
    int i;
    int bestR;
    int bestG;
    int bestB;
    int x;
    int y;
    unsigned char *rowBase;
    int stride;
    unsigned char val;
    unsigned int nib;
    int sum;
    PalEntry *pe;

    idx &= 0x1f;
    scr = (Screen *)g_005db3f0[idx].state;
    if (scr == 0) {
        return;
    }
    format = scr->format;
    {
        int w = scr->width;
        int h = scr->height;
        if (x1 >= w) {
            x1 = w - 1;
        }
        if (y1 >= h) {
            y1 = h - 1;
        }
    }
    {
        int k = g_004d0560[palIdx];
        TextureEntry *te = (k == -1) ? 0 : &g_004c6920[k];
        pal = *(Palette **)te->texture;
    }
    if (pal == 0) {
        return;
    }
    if (pal->vtbl->GetEntries(pal, 0, 0, 16, entries) != 0) {
        fn_45b2b0(0, g_004b6e20);
        return;
    }
    bestB = abs(entries[0].peBlue - entries[1].peBlue);
    bestG = abs(entries[0].peGreen - entries[1].peGreen);
    bestR = abs(entries[0].peRed - entries[1].peRed);
    for (i = 14, pe = &entries[2]; i != 0; i--, pe++) {
        int dB = abs(entries[0].peBlue - pe->peBlue);
        int dG = abs(entries[0].peGreen - pe->peGreen);
        int dR = abs(entries[0].peRed - pe->peRed);
        if (bestB < dB && bestG < dG && bestR < dR) {
            bestB = dB;
            bestG = dG;
            bestR = dR;
        }
    }
    fn_45e770(scr);
    stride = scr->stride;
    if (format == 4) {
        x1 >>= 1;
        x0 >>= 1;
        for (y = y0; y <= y1; y++) {
            rowBase = scr->pixels + y * stride;
            for (x = x0; x <= x1; x++) {
                val = rowBase[x];
                nib = val & 0x0f;
                sum = entries[nib].peBlue + entries[nib].peRed + entries[nib].peGreen;
                if (sum < 0x3c) {
                    rowBase[x] = val & 0xf0;
                } else if (nib == 0) {
                    rowBase[x] = (val & 0xf1) | 0x01;
                }
                val = rowBase[x];
                nib = val >> 4;
                sum = entries[nib].peBlue + entries[nib].peRed + entries[nib].peGreen;
                if (sum < 0x3c) {
                    rowBase[x] = rowBase[x] & 0x0f;
                } else if (nib == 0) {
                    rowBase[x] = (rowBase[x] & 0x0f) | 0x10;
                }
            }
        }
    } else {
        for (y = y0; y <= y1; y++) {
            rowBase = scr->pixels + y * stride;
            for (x = x0; x <= x1; x++) {
                val = rowBase[x];
                nib = val & 0x0f;
                sum = entries[nib].peBlue + entries[nib].peRed + entries[nib].peGreen;
                if (sum < 0x3c) {
                    rowBase[x] = 0;
                } else if (nib == 0) {
                    rowBase[x] = 1;
                }
            }
        }
    }
    fn_45e7e0(scr);
    entries[0].peBlue = 0;
    entries[0].peGreen = 0;
    entries[0].peRed = 0;
    if (invertFlag) {
        for (i = 1; i < 16; i++) {
            entries[i].peBlue = (unsigned char)((255 - entries[i].peBlue) >> 1);
            entries[i].peGreen = (unsigned char)((255 - entries[i].peGreen) >> 1);
            entries[i].peRed = (unsigned char)((255 - entries[i].peRed) >> 1);
        }
    }
    pal->vtbl->SetEntries(pal, 0, 0, 16, entries);
}
