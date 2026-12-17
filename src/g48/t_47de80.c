/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047de80..0x0047dfa0 (TU 48, 281 B code / 288 B span).
 * - __fastcall(ecx=dst, edx=src, stack: stream, unused), ret 0x8.
 */
#include <string.h>
#pragma intrinsic(memset)
#pragma intrinsic(memcpy)

typedef unsigned char u8;
typedef unsigned int u32;

void __fastcall t_47de80(u8 *dst, u8 *src, u8 *stream, int unused)
{
    int out;
    int bp;
    u8 *sp;
    int count;

    (void)unused;
    out = 0;
    sp = stream;
    bp = 0;
    do {
        u8 bit;
        bit = (u8)(1 << bp);
        bit &= *sp;
        bp++;
        sp += bp >> 3;
        bp &= 7;
        if (bit == 0) {
            u32 v;
            v = *(u32 *)sp;
            v = (v << (19 - bp)) >> 19;
            bp += 13;
            sp += bp >> 3;
            bp &= 7;
            count = (int)v >> 5;
            memset(dst + out, (u8)(v & 0x1f), (size_t)count);
        } else {
            u8 flag;
            u32 v;
            flag = (u8)((*(u32 *)sp << (31 - bp)) >> 31);
            bp++;
            sp += bp >> 3;
            bp &= 7;
            v = *(u32 *)sp;
            v = (v << (7 - bp)) >> 7;
            bp += 25;
            sp += bp >> 3;
            bp &= 7;
            count = (int)v >> 17;
            if (flag == 0) {
                memcpy(dst + out, dst + (v & 0x1ffff), (size_t)count);
            } else {
                memcpy(dst + out, src + (v & 0x1ffff), (size_t)count);
            }
        }
        out += count;
    } while (out < 0x12c00);
}
