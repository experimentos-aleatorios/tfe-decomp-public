/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0047bcb0..0x0047bd5f (168 B code / 176 B span incl. nops).
 * Semantics: Convert 256 ARGB1555 palette entries to ARGB8888 via fn_45ec00(0x400).
 * Note: PC.EXE itself emits `shr ecx,0xf; mov [esp+0x1c],ecx; mov ecx,0; je +0` (0x47bcfc..0x47bd08)
 * from the original PS1 STP alpha bit test disabled to 0 during the PC port.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int * __fastcall fn_45ec00(int a1);

unsigned int * __fastcall t_47bcb0(const unsigned short *src)
{
    unsigned int *out;
    unsigned int *p;
    int count;
    int hi;

    out = fn_45ec00(0x400);
    p = out;
    count = 0x100;
    hi = 0;
    do {
        unsigned short w;
        unsigned int v;
        unsigned int r;
        unsigned int g;
        unsigned int b;
        unsigned int a;
        unsigned int packed;

        w = *src;
        v = (unsigned int)w;
        r = (v >> 7) & 0xF8u;
        g = (v >> 2) & 0xF8u;
        b = (v & 0x1Fu) << 3;
        hi = (int)(v >> 15);
        a = 0;
        if (hi != 0) {
            a = 0;
        }
        if (w == 0) {
            a = 0xFFu;
        }
        packed = (unsigned int)(unsigned char)a;
        packed = (packed << 8) | (unsigned int)(unsigned char)r;
        packed = (packed << 8) | (unsigned int)(unsigned char)g;
        packed = (packed << 8) | (unsigned int)(unsigned char)b;
        *p = packed;
        p = p + 1;
        src = src + 1;
        count = count - 1;
    } while (count != 0);
    if (hi)
        return out;
    return out;
}
