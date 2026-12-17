/*
 * PORT NOTES (r_486e30 / TU 85):
 * - Gouraud-shaded 16-bit (RGB555) horizontal span rasterizer: draws pixels from
 *   x1 to x2 (swapping endpoints if x1 > x2) into `dst`, linearly interpolating
 *   16.16 fixed-point RGB channels (r, g, b) via 5-bit lookup table g_004bc768[].
 * - `x2 -= x1` (signed delta used for idiv, then `x2 + 1` pixels drawn) matches
 *   MSVC 5.0 SP3 `/Gr /O2` register allocation (`ebp` kept live across idiv).
 */

extern unsigned int g_004bc768[];

void __fastcall t_486e30(unsigned short *dst, unsigned int x1, unsigned int x2,
                         int r1, int g1, int b1, int r2, int g2, int b2) {
    unsigned int tmp;
    int t;
    int dr, dg, db;
    int count;
    unsigned short *p;

    if (x1 > x2) {
        tmp = x2; x2 = x1; x1 = tmp;
        t = r2; r2 = r1; r1 = t;
        t = g2; g2 = g1; g1 = t;
        t = b2; b2 = b1; b1 = t;
    }

    x2 -= x1;
    if ((int)x2 != 0) {
        dr = (r2 - r1) / (int)x2;
        dg = (g2 - g1) / (int)x2;
        db = (b2 - b1) / (int)x2;
    }

    p = dst + x1;
    count = (int)x2 + 1;
    while (count--) {
        unsigned short c = (unsigned short)g_004bc768[(unsigned int)r1 >> 16];
        c = (unsigned short)((c << 5) | (unsigned short)g_004bc768[(unsigned int)g1 >> 16]);
        c = (unsigned short)((c << 5) | (unsigned short)g_004bc768[(unsigned int)b1 >> 16]);
        *p++ = c;
        r1 += dr;
        g1 += dg;
        b1 += db;
    }
}
