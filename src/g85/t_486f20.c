/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00486f20..0x0048701f (249 B code / 256 B span, TU 85, GAME).
 * - Semantics: 16-bit (RGB565 via two LUTs) horizontal span rasterizer: draws
 *   pixels from x0 to x1 (swapping endpoints if x0 > x1) into `dst`, linearly
 *   interpolating 16.16 fixed-point RGB channels via g_004bc768[] (5-bit R/B)
 *   and g_004bcf68[] (6-bit G).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int g_004bc768[];
extern unsigned int g_004bcf68[];

void __fastcall t_486f20(unsigned short *dst, unsigned int x0, unsigned int x1,
                         int c0r, int c0g, int c0b,
                         int c1r, int c1g, int c1b)
{
    unsigned short *p;
    int dx;
    int sr, sg, sb;

    if (x0 > x1) {
        unsigned int tx;
        int tr, tg, tb;
        tx = x1; x1 = x0; x0 = tx;
        tr = c0r; tg = c0g; tb = c0b;
        c0r = c1r; c0g = c1g; c0b = c1b;
        c1r = tr; c1g = tg; c1b = tb;
    }

    dx = (int)(x1 - x0);
    if (dx != 0) {
        sr = (c1r - c0r) / dx;
        sg = (c1g - c0g) / dx;
        sb = (c1b - c0b) / dx;
    }

    p = dst + x0;
    while (dx--) {
        unsigned short v;
        v = (unsigned short)g_004bc768[(unsigned int)c0r >> 16];
        v = (unsigned short)(v << 6);
        v |= (unsigned short)g_004bcf68[(unsigned int)c0g >> 16];
        v = (unsigned short)(v << 5);
        v |= (unsigned short)g_004bc768[(unsigned int)c0b >> 16];
        *p++ = v;
        c0r += sr;
        c0g += sg;
        c0b += sb;
    }
}
