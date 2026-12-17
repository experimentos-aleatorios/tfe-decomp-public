/*
 * probes/r_46e3d0/cand.c -- Clean C reconstruction of 0x0046e3d0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e3d0..0x0046e4b0 (224 B, TU 30 / GAME).
 * - Semantics: Builds a 65536-entry color lookup table at *g_00a8448c.
 *   When mode == 4, source indices are 15-bit RGB555; otherwise they are
 *   16-bit RGB565.  Components are widened by one bit, transformed in place
 *   by fn_46e9e0, then repacked into the destination format.
 * - Globals: g_00a8448c (unsigned int * table base pointer).
 * - Callees: fn_46e9e0 (transforms three component values in place).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int *g_00a8448c;
extern void __fastcall fn_46e9e0(unsigned int *r, unsigned int *g, unsigned int *b);

void __fastcall t_46e3d0(int mode)
{
    unsigned int i;
    unsigned int r;
    unsigned int g;
    unsigned int b;

    if (mode == 4) {
        for (i = 0; i < 0x10000; i++) {
            r = ((i >> 10) & 0x1f) * 2;
            g = ((i >> 5) & 0x1f) * 2;
            b = (i & 0x1f) * 2;
            fn_46e9e0(&r, &g, &b);
            g_00a8448c[i] = (((r / 2) * 32 + (g / 2)) * 32) + (b / 2);
        }
    } else {
        for (i = 0; i < 0x10000; i++) {
            g = ((i >> 5) & 0x3f);
            r = ((i >> 11) & 0x1f) * 2;
            b = (i & 0x1f) * 2;
            fn_46e9e0(&r, &g, &b);
            g_00a8448c[i] = (((r / 2) * 64 + g) * 32) + (b / 2);
        }
    }
}
