/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00434b10..0x00434c00 (TU 17, 232 B code / 240 B span).
 * - __fastcall(ecx=flags, edx=key, stack: p, entries); ret 0x8.
 * - Scans u16 entries for matching low-13-bit key under active (bit 7) or
 *   inactive state in *p, toggling bit 7 of *p and bit 0x2000 of the entry.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

int __fastcall t_434b10(u32 flags, u32 key, u8 *p, u16 *entries)
{
    u8 val;
    int count;
    int i;
    u16 *ep;

    val = *p;
    count = *p;
    if (count == 0)
        return 0;

    if (count & 0x80) {
        ep = entries;
        i = 0;
        if (count > 0) {
            while (i < count) {
                u16 e = *ep;
                u32 ec = e & 0xFFFFu;
                ec = ec & ~0xE000u;
                if (ec == key) {
                    if (flags & 0x10000u) {
                        if ((e & 0x4000u) == 0)
                            return 0;
                    } else {
                        if ((e & 0x8000u) == 0)
                            return 0;
                    }
                }
                i++;
                ep++;
                if (i >= count) break;
            }
        }
        *p = (u8)(val & 0x7Fu);
        *ep &= (u16)~0x2000u;
        return 0;
    }

    i = 0;
    if (i < count) {
        ep = entries;
        while (i < count) {
            u16 e = *ep;
            u32 ec = e & 0xFFFFu;
            ec = ec & ~0xE000u;
            if (ec == key) {
                if (flags & 0x10000u) {
                    if ((e & 0x4000u) == 0)
                        goto found;
                } else {
                    if ((e & 0x8000u) == 0)
                        goto found;
                }
            }
            i++;
            ep++;
        }
    }
    return 0;

found:
    *p = (u8)(val | 0x80u);
    *ep |= 0x2000u;
    return 1;
}
