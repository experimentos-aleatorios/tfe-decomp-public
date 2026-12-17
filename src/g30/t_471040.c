#include <stdio.h>
/* 
 * probes/r_471040/cand.c -- Clean C reconstruction of 0x00471040 (147 B code / 160 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471040..0x004710e0 (TU 30, GAME region).
 * - Semantics: Reads up to `count` bytes from a stream-like object into `dst`.
 *   Validates object (non-null, type==1, count>=0). Clamps count to remaining
 *   data (inner->size - pos). If g_007a09e4 is set, delegates to fn_470e40;
 *   otherwise copies from g_007a09cc + pos via memcpy (rep movsd/movsb).
 *   Advances pos and returns bytes read. Returns 0 if at end, -1 on invalid input.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#pragma intrinsic(memcpy)

#include <string.h>

typedef struct StreamInner {
    unsigned char pad0[0xF8];
    int size; /* +0xF8 */
} StreamInner;

typedef struct Stream {
    int type;            /* +0x00 */
    int pos;             /* +0x04 */
    unsigned char pad8[4];
    StreamInner *inner;  /* +0x0C */
} Stream;

extern int g_007a09e4;
extern unsigned char *g_007a09cc;

extern void __fastcall fn_470e40(void *dst, int pos, int count);

int __fastcall t_471040(Stream *s, void *dst, int count)
{
    int size;

    if (s != 0 && s->type == 1 && count >= 0) {
        size = s->inner->size;
        if (s->pos == size)
            return 0;
        if (s->pos + count > size)
            count = size - s->pos;

        if (g_007a09e4 != 0) {
            fn_470e40(dst, s->pos, count);
        } else {
            memcpy(dst, g_007a09cc + s->pos, (unsigned int)count);
        }
        s->pos += count;
        return count;
    }
    return -1;
}