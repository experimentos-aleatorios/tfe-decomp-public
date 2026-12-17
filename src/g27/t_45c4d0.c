/*
 * probes/r_45c4d0/READABLE.c -- Clean C reconstruction of 0x0045c4d0 (304 B code / 304 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c4d0..0x0045c600 (TU 27, GAME).
 * - Semantics: Copies `text` into a 256-byte stack buffer, converts ANSI->OEM in-place
 *   back into `text` via USER32!CharToOemA(buf, text), then if `font != NULL` renders
 *   each character via fn_45c600 using either fixed spacing (`font->width`) or
 *   proportional spacing (`font->advance[ch - font->base]`).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 304/304 B, 0 differing bytes, 3 relocs exact (__imp__CharToOemA@8 + 2x fn_45c600),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <windows.h>
#include <string.h>

#pragma intrinsic(memcpy, strcpy)

typedef struct GlyphFont {
    char pad0[0x08];
    int width;              /* +0x08 */
    char pad0c[0x0c];
    unsigned int base;      /* +0x18 */
    unsigned int count;     /* +0x1c */
    unsigned char *advance; /* +0x20 */
} GlyphFont;

extern void __fastcall fn_45c600(GlyphFont *font, int color, int code, int x, int a4, int a5);

void __fastcall t_45c4d0(GlyphFont *font, int color, char *text, int x, int a5, int a6)
{
    char buf[0x100];
    unsigned int len;
    unsigned int i;
    unsigned char ch;
    int xpos;

    strcpy(buf, text);
    CharToOemA(buf, text);

    if (font == 0)
        return;

    len = strlen(text);

    if (font->advance == 0) {
        for (i = 0; i < len; i++)
            fn_45c600(font, color, (unsigned char)text[i], x + i * font->width, a5, a6);
        return;
    }

    xpos = x;
    for (i = 0; i < len; i++) {
        ch = (unsigned char)text[i];
        if (ch >= font->base && ch <= font->base + font->count) {
            fn_45c600(font, color, ch, xpos, a5, a6);
            xpos += font->advance[ch - font->base];
        }
    }
}
