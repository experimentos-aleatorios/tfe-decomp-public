/*
 * probes/r_4780f0/cand.c -- Clean C reconstruction of 0x004780f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004780f0..0x0047854f (1112 B code / 1120 B span, TU 31, GAME).
 * - MakePalette(): query the 5-dword pixel descriptor, allocate the palette
 *   buffer, then convert 256 source pixels into the requested palette format.
 * - Word formats pack a 5/6-bit RGB triple into a 16-bit entry; byte formats
 *   emit the 3 or 4 components of the source pixel.
 * - All converters index src[i]; MSVC 5.0 strength-reduces this into a
 *   running pointer, leaving the parameter register free for the loop count.
 */

#include <windows.h>

extern int __fastcall fn_478550(int id, int *out0, int *out4, int *out8, int *outC, int *out10);
extern void *__fastcall fn_45ec00(int size);
extern int __cdecl fn_45b2b0(int level, const char *msg);

extern const char g_004b6d18[];

unsigned short * __fastcall t_4780f0(unsigned int *src, int id)
{
    int size, a, b, c, d;
    unsigned short *palette;
    unsigned short *p;
    unsigned char *q;
    int i, n;

    if (!fn_478550(id, &size, &a, &b, &c, &d))
        return 0;

    palette = (unsigned short *)fn_45ec00(size << 8);
    p = palette;
    q = (unsigned char *)palette;

    switch (id) {
    case 4: {
        unsigned int *s = src;
        for (i = 0; i < 256; i++, s++)
            *p++ = (unsigned short)((((*s & 0xf8) << 5) | ((*s >> 8) & 0xf8)) << 2 | ((*s >> 19) & 0x1f));
        return palette; }
    case 8:
        for (i = 0; i < 256; i++)
            *p++ = (unsigned short)((((((src[i] >> 24) & 0xff80) << 1) | (src[i] & 0xf8)) << 5 | ((src[i] >> 8) & 0xf8)) << 2 | ((src[i] >> 19) & 0x1f));
        return palette;
    case 16:
        for (i = 0; i < 256; i++)
            *p++ = (unsigned short)((((src[i] & 0xfff8) << 5) | ((src[i] >> 8) & 0xfc)) << 3 | ((src[i] >> 19) & 0x1f));
        return palette;
    case 32:
        for (n = 0; n < 256; n++) {
            *q++ = (unsigned char)(src[n] >> 16);
            *q++ = (unsigned char)(src[n] >> 8);
            *q++ = (unsigned char)src[n];
        }
        return palette;
    case 64:
        for (n = 0; n < 256; n++) {
            *q++ = (unsigned char)(src[n] >> 16);
            *q++ = (unsigned char)(src[n] >> 8);
            *q++ = (unsigned char)src[n];
            *q++ = (unsigned char)(src[n] >> 24);
        }
        return palette;
    case 128:
        for (n = 0; n < 256; n++) {
            *q++ = (unsigned char)(src[n] >> 16);
            *q++ = (unsigned char)(src[n] >> 8);
            *q++ = (unsigned char)src[n];
            *q++ = 0;
        }
        return palette;
    case 256:
        for (i = 0; i < 256; i++)
            *p++ = (unsigned short)((((src[i] >> 8) & 0xf8) | (((src[i] >> 16) & 0xf8) << 5)) << 2 | ((src[i] >> 3) & 0x1f));
        return palette;
    case 512:
        for (i = 0; i < 256; i++)
            *p++ = (unsigned short)((((((src[i] >> 24) & 0xff80) << 1) | ((src[i] >> 16) & 0xf8)) << 5 | ((src[i] >> 8) & 0xf8)) << 2 | ((src[i] >> 3) & 0x1f));
        return palette;
    case 1024:
        for (i = 0; i < 256; i++)
            *p++ = (unsigned short)(
                ((((src[i] >> 16) & 0xfff8) << 5) | ((src[i] >> 8) & 0xfc)) << 3
                | ((src[i] >> 3) & 0x1f));
        return palette;
    case 2048:
        for (n = 0; n < 256; n++) {
            *q++ = (unsigned char)src[n];
            *q++ = (unsigned char)(src[n] >> 8);
            *q++ = (unsigned char)(src[n] >> 16);
        }
        return palette;
    case 4096:
        for (n = 0; n < 256; n++) {
            *q++ = (unsigned char)(src[n] >> 16);
            *q++ = (unsigned char)(src[n] >> 8);
            *q++ = (unsigned char)src[n];
            *q++ = (unsigned char)(src[n] >> 24);
        }
        return palette;
    case 8192:
        for (n = 0; n < 256; n++) {
            *q++ = (unsigned char)src[n];
            *q++ = (unsigned char)(src[n] >> 8);
            *q++ = (unsigned char)(src[n] >> 16);
            *q++ = 0;
        }
        return palette;
    case 0x4000:
        for (i = 0; i < 256; i++)
            *p++ = (unsigned short)((((((src[i] >> 24) & 0xfff0) << 4) | (src[i] & 0xf0)) << 4 | ((src[i] >> 20) & 0xf)) | ((src[i] >> 8) & 0xf0));
        return palette;
    case 0x8000: {
        unsigned int *s = src;
        for (i = 0; i < 256; i++, s++)
            *p++ = (unsigned short)((((((*s >> 24) & 0xfff0) << 4) | ((*s >> 16) & 0xf0)) << 4 | ((*s >> 8) & 0xf0)) | ((*s >> 4) & 0xf));
        return palette; }
    default:
        fn_45b2b0(0, g_004b6d18);
        return 0;
    }
}
