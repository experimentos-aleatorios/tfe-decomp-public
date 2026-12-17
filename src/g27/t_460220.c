/* PORT NOTES: RGB555 -> packed palette; short blue, computed at third stage. */
extern unsigned int *__fastcall fn_45ec00(unsigned int size);
typedef unsigned int U; /* palette word */
U *__fastcall t_460220(unsigned short *src)
{
    U *base; int i;
    base = fn_45ec00(0x400);
    for (i = 0; i < 256; i++) {
        base[i] = (base[i] & 0xFF00FFFFu) | ((U)(((src[i] & 0x7C00) >> 10) << 3) << 16);
        base[i] = (base[i] & 0xFFFF00FFu) | ((U)(((src[i] & 0x03E0) >> 5) << 3) << 8);
        base[i] = (base[i] & 0xFFFFFF00u) | ((U)(src[i] & 0x1Fu) << 3);
        if (src[i] == 0) base[i] &= 0x00FFFFFFu; else base[i] |= 0xFF000000u;
    }
    return base;
}
