#include <stdio.h>
#include <string.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00481a50 (TU 83, GAME), 358 B code / 368 B span.
 * - __fastcall(clut = ECX): builds a 0x200-entry shaded palette (0xa08 bytes)
 *   from a 16-entry CLUT and returns the allocated palette.
 * - +0xa00 records the first 0x8000 ("semi") entry index | 0x100;
 *   +0xa04 records 0x100 once a zero entry has been seen.
 */

typedef struct G00a86160 {
    char pad_00[0x2c];
    int field_2c;
} G00a86160;

typedef struct Palette {
    unsigned int color[0x200];
    unsigned char reserved_800[0x200];
    int field_a00;
    int field_a04;
} Palette;

extern G00a86160 *g_00a86160;
extern void *__fastcall fn_45ec00(unsigned int size);

Palette *__fastcall t_481a50(unsigned short *clut)
{
    Palette *pal;
    int g, b, r, depth;
    int i;
    unsigned short *p;
    int shade;

    pal = fn_45ec00(0xa08);
    shade = 0;
    pal->field_a04 = 0;
    pal->field_a00 = 0;

    do {
        i = 0;
        p = clut;
        do {
            unsigned short c = *p;

            if (c != 0) {
                b = (c >> 10) & 0x1f;
                g = (c >> 5) & 0x1f;
                r = c & 0x1f;
                depth = g_00a86160->field_2c;

                if (depth == 0x10)
                    g <<= 1;

                r = (shade * r) >> 4;
                g = (shade * g) >> 4;
                b = (shade * b) >> 4;

                if (r > 0x1f) {
                    r = 0x1f;
                }
                if (b > 0x1f) {
                    b = 0x1f;
                }
                if (g < 1) {
                    g = 1;
                }

                if (depth == 4) {
                    if (g > 0x1f)
                        g = 0x1f;
                    r = (r << 5) | g;
                } else {
                    if (g > 0x3f)
                        g = 0x3f;
                    r = (r << 6) | g;
                }
                r = (r << 5) | b;
                pal->color[(shade << 4) + i] = (unsigned short)r * 0x10001;

                if (*p == 0x8000 && pal->field_a00 == 0)
                    pal->field_a00 = i | 0x100;
            } else {
                pal->color[i + (shade << 4)] = 0;
                pal->field_a04 = 0x100;
            }

            i++;
            p++;
        } while (i < 16);
        shade++;
    } while (shade < 0x20);

    return pal;
}
