/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00476210 (TU 31, 258 B code / 272 B span).
 * - __fastcall: ecx=pal (saved to esi), edx clobbered. Returns dst in eax.
 * - Reads 13-byte GIF header via g_00a81c40, validates magic/version/flags.
 * - memset 0x300 via rep stosd, memcpy via rep movsd/movsb, then >>2 loop.
 */
#include <string.h>
#include <stdlib.h>

#pragma intrinsic(memset, memcpy)

extern unsigned char *g_00a81c40;
extern int g_00a7fc24;

extern int __cdecl fn_49cb40(const void *a, const void *b, unsigned int n);
extern void __cdecl fn_45b2b0(int a, const char *msg);
extern unsigned char *__fastcall fn_473100(void);

extern const char g_004b6974[]; /* "GIF" */
extern const char g_004bdc24[]; /* "Invalid GIF file format 2" */
extern const char g_004bdc40[]; /* "Invalid GIF file format 1" */

unsigned char *__fastcall t_476210(unsigned char *pal)
{
    unsigned char buf[13];
    int i;
    unsigned char b10;
    unsigned char *dst;

    for (i = 0; i < 13; i++) {
        buf[i] = *g_00a81c40;
        g_00a81c40++;
    }

    if (fn_49cb40(buf, g_004b6974, 3) != 0 ||
        buf[3] < '0' || buf[3] > '9' ||
        buf[4] < '0' || buf[4] > '9' ||
        buf[5] < 'A' || buf[5] > 'z') {
        fn_45b2b0(0, g_004bdc40);
    }

    b10 = buf[10];
    g_00a7fc24 = 1 << ((b10 & 0x0F) + 1);
    if ((b10 & 0x80) == 0) {
        fn_45b2b0(0, g_004bdc24);
    }

    if (pal != 0) {
        dst = pal;
    } else {
        dst = fn_473100();
    }

    memset(dst, 0, 0x300);

    g_00a7fc24 = g_00a7fc24 * 3;
    memcpy(dst, g_00a81c40, g_00a7fc24);
    g_00a81c40 += g_00a7fc24;

    for (i = 0; i < 0x300; i++) {
        dst[i] = (unsigned char)(dst[i] >> 2);
    }

    return dst;
}
