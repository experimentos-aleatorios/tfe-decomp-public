/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00420630 (TU 12, leaf).
 * __fastcall, ecx=p. Zeroes/sets fields, masks flags.
 * Uses al=0 across stores; dword load/and-al/store at 0x294 matches target.
 * eax live at ret holds masked 0x294 dword.
 */
unsigned int __fastcall t_420630(void *p)
{
    unsigned char *q = (unsigned char *)p;
    unsigned char al = 0;
    unsigned int v;

    if (q[0x304] != 0) {
        q[0x306] = 0x7f;
    } else {
        q[0x306] = al;
    }

    *(unsigned short *)(q + 0x2e8) &= 0xff40;
    q[0x305] = al;
    q[0x30b] = al;
    q[0x30a] = al;
    q[0x308] = al;
    q[0x309] = al;
    q[0x303] = al;
    q[0x302] = al;

    v = *(unsigned int *)(q + 0x294);
    v &= 0xFFFFFFE7u;
    *(unsigned int *)(q + 0x294) = v;

    {
        unsigned char *nx = *(unsigned char **)(q + 0x18);
        *(unsigned short *)(nx + 0x2e8) &= 0xffdf;
    }

    return v;
}