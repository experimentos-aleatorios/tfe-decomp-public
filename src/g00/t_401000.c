/*
 * src/g00/t_401000.c -- Clean C reconstruction of 0x00401000 (68 B + 12 B align = 80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401000..0x00401050 (TU 0, first function in .text).
 * - Semantics: Initializes 2 double-buffered PS1-style POLY_FT4 arrays (128 entries each,
 *   stride 0x28 = 40 B, buffer stride 0x1400 = 5120 B) at 0x00a70b00: calls SetPolyFT4
 *   (0x457100), SetSemiTrans(p, 0) (0x457660), and sets neutral RGB tint (r0=g0=b0=0x80).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct PolyFT4 {
    unsigned char pad0[4];
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    unsigned char pad8[32];
} PolyFT4; /* sizeof == 0x28 */

typedef struct DrawBufPolys {
    PolyFT4 poly[128];
} DrawBufPolys; /* sizeof == 0x1400 */

extern DrawBufPolys g_00a70b00[2];
extern void __fastcall fn_457100(PolyFT4 *p);
extern void __fastcall fn_457660(PolyFT4 *p, int abe);

void __fastcall t_401000(void)
{
    int i, j;
    for (i = 0; i < 128; i++) {
        for (j = 0; j < 2; j++) {
            fn_457100(&g_00a70b00[j].poly[i]);
            fn_457660(&g_00a70b00[j].poly[i], 0);
            g_00a70b00[j].poly[i].b0 = 0x80;
            g_00a70b00[j].poly[i].g0 = 0x80;
            g_00a70b00[j].poly[i].r0 = 0x80;
        }
    }
}
