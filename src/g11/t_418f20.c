#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * probes/r_418f20/cand.c -- reconstruction of 0x00418f20 (PC.EXE)
 *
 * PORT NOTES:
 *  - __fastcall(int idx, int mode_arg); entity stride 0x24, flags at +4,
 *    bitfield at +0x18, byte stream at +0x1c.
 *  - High-bit path walks the stream once per nibble of flags&0xf, swapping
 *    nibble bit 2 for bit 8 when mode is odd (bit 2 only when mode is even).
 *  - Low path rewrites nibbles unconditionally when bit 2 is set.
 *  - Two out-words from fn_440230 feed fn_419d50; tail plays a sound.
 *  - Compiler: MSVC 5.0 SP3 (/nologo /Gr /O2 /c).
 */

typedef struct Entity418F20 {
    unsigned char pad00[4];
    unsigned int flags;         /* 0x04 */
    unsigned char pad08[0x10];  /* 0x08..0x17 */
    int bits;                   /* 0x18 */
    unsigned char *stream;      /* 0x1c */
    unsigned char pad20[4];     /* 0x20..0x23 */
} Entity418F20;                 /* sizeof == 0x24 */

typedef struct Stream418F20 {
    unsigned char header[10];   /* 0x00..0x09 */
    short len;                  /* 0x0a */
} Stream418F20;

typedef struct Tail418F20 {
    short call;                 /* 0x00 */
    short flag;                 /* 0x02 */
} Tail418F20;                   /* sizeof == 0x04 */

extern Entity418F20 *g_00a2fa00;
extern char g_00a37cec[];
extern int g_00a5f660[];
extern int g_00a5fe80[];

extern int __fastcall fn_440230(int idx, int i, int *a, int *b, int *c, int *d);
extern void __fastcall fn_419d50(int r, int a, int b);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);

void __fastcall t_418f20(int idx, int mode_arg)
{
    short result = 0;
    int bits = g_00a2fa00[idx].bits;
    int flags = g_00a2fa00[idx].flags;
    unsigned char *p = g_00a2fa00[idx].stream;
    int v1;
    int v2;

    if (flags & 0x20000000) {
        short i;

        p += 4;
        for (i = 0; i < (g_00a2fa00[idx].flags & 0xf); i++) {
            if (mode_arg & 1) {
                if (bits & 2) {
                    int r = fn_440230(idx, i, &v2, &v1, g_00a5fe80, g_00a5f660);
                    if (r != 0) {
                        fn_419d50(r - 1, v2, v1);
                        result = 1;
                    }
                    g_00a2fa00[idx].bits &= ~(2 << (i * 4));
                    g_00a2fa00[idx].bits |= 8 << (i * 4);
                }
            } else {
                if (bits & 8) {
                    int r = fn_440230(idx, i, &v2, &v1, g_00a5fe80, g_00a5f660);
                    if (r != 0) {
                        fn_419d50(r - 1, v2, v1);
                        result = 1;
                    }
                    g_00a2fa00[idx].bits &= ~(2 << (i * 4));
                }
            }
            if (bits & 0xf)
                p += 10 + ((Stream418F20 *)p)->len * 2;
            else
                p += 10;
            bits >>= 4;
        }
    } else {
        short i;

        for (i = 0; i < (g_00a2fa00[idx].flags & 0xf); i++, bits >>= 4) {
            if (bits & 2) {
                g_00a2fa00[idx].bits &= ~(2 << (i * 4));
                g_00a2fa00[idx].bits |= 8 << (i * 4);
                result = 1;
            }
        }
    }

    if (result != 0) {
        int k = ((g_00a2fa00[idx].flags >> 0x12) & 0xf) << 2;

        if (*(short *)(g_00a37cec + k + 2) != 0) {
            short s = *(short *)(g_00a37cec + k);

            if (s != 0)
                fn_42e740(s, 0x2666, 2, 0);
        }
    }
}
