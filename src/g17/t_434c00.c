/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00434c00..0x00434c90 (137 B code / 144 B span, TU 17, GAME).
 * - Semantics: Scans d[0..count-1] for entry matching comparand (masked 0x1FFF);
 *   if found, checks flag bit (0x4000 if flags&0x10000, else 0x8000), sets high bit
 *   on *a and 0x20 on matched entry high byte, returns 1. Returns 0 on no match/invalid.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

int __fastcall t_434c00(u32 flags, u32 comparand, u8 *a, u16 *d)
{
    int count;
    int i;
    u16 *p;

    count = *a & 0xFF;
    if (count == 0)
        goto ret0;
    if (count & 0x80)
        goto ret0;

    for (i = 0; i < count; i++) {
        u16 v;
        u32 key;
        p = &d[i];
        v = *p;
        key = (u32)v & 0xFFFFu;
        key &= 0xFFFF1FFFu;
        if (key == comparand) {
            if (flags & 0x10000) {
                if ((v & 0x4000) == 0)
                    goto found;
            } else {
                if ((v & 0x8000) == 0)
                    goto found;
            }
        }
    }
    return 0;

found:
    *a |= 0x80;
    *p |= 0x2000;
    return 1;

ret0:
    return 0;
}
