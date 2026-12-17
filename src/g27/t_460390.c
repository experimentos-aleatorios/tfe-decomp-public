#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00460390, TU 27.  MSVC 5.0 SP3 /Gr /O2 /c.
 * - __fastcall t_460390(unsigned int *src, int format): builds a 256-entry
 *   palette.  fn_464610(format, &s0..&s4) queries the palette layout; s0
 *   drives the allocation size (s0 << 8) and every arm converts 256 source
 *   dwords, returning the allocated buffer.
 * - The destination may alias the source, so each component re-reads *src;
 *   MSVC narrows those loads (byte/word) by itself - keep plain int math.
 */

extern int __fastcall fn_464610(int key, int *o0, int *o1, int *o2, int *o3, int *o4);
extern int __fastcall fn_45ec00(int a1);
extern int __cdecl fn_45b2b0(int a1, ...);
extern const char g_004b6d18[];

int __fastcall t_460390(unsigned int *src, int format)
{
    int s0, s1, s2, s3, s4;
    int i;
    int result;
    unsigned short *dst;
    unsigned char *pb;

    if (!fn_464610(format, &s0, &s1, &s2, &s3, &s4))
        return 0;
    result = fn_45ec00(s0 << 8);
    dst = (unsigned short *)result;
    pb = (unsigned char *)result;

    switch (format) {
    case 4:
        for (i = 0; i < 256; i++) {
            *dst++ = (unsigned short)((((src[i] & 0xf8) << 5) | ((src[i] >> 8) & 0xf8)) << 2 | ((src[i] >> 19) & 0x1f));
        }
        return result;
    case 8:
        for (i = 0; i < 256; i++) {
            *dst++ = (unsigned short)(((((((src[i] >> 24) & 0xff80) << 1) | (src[i] & 0xf8)) << 5) | ((src[i] >> 8) & 0xf8)) << 2 | ((src[i] >> 19) & 0x1f));
        }
        return result;
    case 16:
        for (i = 0; i < 256; i++) {
            *dst++ = (unsigned short)((((src[i] & 0xfff8) << 5) | ((src[i] >> 8) & 0xfc)) << 3 | ((src[i] >> 19) & 0x1f));
        }
        return result;
    case 32:
        for (i = 0; i < 256; i++) {
            *pb++ = (unsigned char)(src[i] >> 16);
            *pb++ = (unsigned char)(src[i] >> 8);
            *pb++ = (unsigned char)src[i];
        }
        return result;
    case 64:
        for (i = 0; i < 256; i++) {
            *pb++ = (unsigned char)(src[i] >> 16);
            *pb++ = (unsigned char)(src[i] >> 8);
            *pb++ = (unsigned char)src[i];
            *pb++ = (unsigned char)(src[i] >> 24);
        }
        return result;
    case 128:
        for (i = 0; i < 256; i++) {
            *pb++ = (unsigned char)(src[i] >> 16);
            *pb++ = (unsigned char)(src[i] >> 8);
            *pb++ = (unsigned char)src[i];
            *pb++ = 0;
        }
        return result;
    case 256:
        for (i = 0; i < 256; i++) {
            *dst++ = (unsigned short)(((((src[i] >> 16) & 0xf8) << 5) | ((src[i] >> 8) & 0xf8)) << 2 | ((src[i] >> 3) & 0x1f));
        }
        return result;
    case 512:
        for (i = 0; i < 256; i++) {
            *dst++ = (unsigned short)(((((((src[i] >> 24) & 0xff80) << 1) | ((src[i] >> 16) & 0xf8)) << 5) | ((src[i] >> 8) & 0xf8)) << 2 | ((src[i] >> 3) & 0x1f));
        }
        return result;
    case 1024:
        for (i = 0; i < 256; i++) {
            *dst++ = (unsigned short)(((((src[i] >> 16) & 0xfff8) << 5) | ((src[i] >> 8) & 0xfc)) << 3 | ((src[i] >> 3) & 0x1f));
        }
        return result;
    case 2048:
        for (i = 0; i < 256; i++) {
            *pb++ = (unsigned char)src[i];
            *pb++ = (unsigned char)(src[i] >> 8);
            *pb++ = (unsigned char)(src[i] >> 16);
        }
        return result;
    case 4096:
        for (i = 0; i < 256; i++) {
            *pb++ = (unsigned char)src[i];
            *pb++ = (unsigned char)(src[i] >> 8);
            *pb++ = (unsigned char)(src[i] >> 16);
            *pb++ = (unsigned char)(src[i] >> 24);
        }
        return result;
    case 8192:
        for (i = 0; i < 256; i++) {
            *pb++ = (unsigned char)src[i];
            *pb++ = (unsigned char)(src[i] >> 8);
            *pb++ = (unsigned char)(src[i] >> 16);
            *pb++ = 0;
        }
        return result;
    case 16384:
        for (i = 0; i < 256; i++) {
            unsigned int c = src[i];
            *dst++ = (unsigned short)((((((src[i] >> 24) & 0xfff0) << 4) | (src[i] & 0xf0)) << 4 | ((src[i] >> 20) & 0xf)) | ((c >> 8) & 0xf0));
        }
        return result;
    case 32768:
        for (i = 0; i < 256; i++) {
            *dst++ = (unsigned short)((((((src[i] >> 24) & 0xfff0) << 4) | ((src[i] >> 16) & 0xf0)) << 4 | ((src[i] >> 8) & 0xf0)) | ((src[i] >> 4) & 0xf));
        }
        return result;
    default:
        fn_45b2b0(0, g_004b6d18);
        return 0;
    }
}
