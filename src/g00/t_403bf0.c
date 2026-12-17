/*
 * probes/r_403bf0/READABLE.c -- Clean C reconstruction of 0x00403bf0 (384 B code / 384 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00403bf0..0x00403d70 (TU 0, GAME region).
 * - Semantics: Initializes four PS1-style POLY_FT4 sprite/tile primitive tables:
 *     1) g_00a6b120[2][256]: SetPolyFT4 (fn_457100), tpage = fn_457590(0, 1, 0x380, 0),
 *        clut = 0x40e0, SetSemiTrans(p, 1) (fn_457660).
 *     2) g_00a6afe0[2][4] & g_00a6ade0[2][6]: SetPolyFT4 on both, SetSemiTrans on
 *        g_00a6ade0, tpage = fn_457590(0, 1, 0x380, 0), clut = 0x4120.
 *     3) g_00a6ade0[2][3*2]: sets UV coordinates (0x00/0x3f x 0xc0/0xcf) in alternating
 *        pairs across all 12 entries.
 *     4) g_00a704c0[2][3]: SetPolyFT4, tpage, clut = 0x4160, SetSemiTrans, and UVs
 *        (0x40..0x44 x 0xc0..0xdf).
 *   Sets g_004c6334 = 13 and calls fn_403a90(), fn_403b90().
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 384/384 B span, 0 differing bytes, relocs=22, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct PolyFT4 {
    unsigned int tag;   /* +0x00 */
    u8 r0;              /* +0x04 */
    u8 g0;              /* +0x05 */
    u8 b0;              /* +0x06 */
    u8 code;            /* +0x07 */
    short x0;           /* +0x08 */
    short y0;           /* +0x0a */
    u8 u0;              /* +0x0c */
    u8 v0;              /* +0x0d */
    u16 clut;           /* +0x0e */
    short x1;           /* +0x10 */
    short y1;           /* +0x12 */
    u8 u1;              /* +0x14 */
    u8 v1;              /* +0x15 */
    u16 tpage;          /* +0x16 */
    short x2;           /* +0x18 */
    short y2;           /* +0x1a */
    u8 u2;              /* +0x1c */
    u8 v2;              /* +0x1d */
    u16 pad1e;          /* +0x1e */
    short x3;           /* +0x20 */
    short y3;           /* +0x22 */
    u8 u3;              /* +0x24 */
    u8 v3;              /* +0x25 */
    u16 pad26;          /* +0x26 */
} PolyFT4; /* sizeof == 0x28 */

typedef struct Block256 {
    PolyFT4 e[256];
} Block256;

typedef struct Block4 {
    PolyFT4 e[4];
} Block4;

typedef struct Block6 {
    PolyFT4 e[6];
} Block6;

extern Block256 g_00a6b120[2];
extern Block6 g_00a6ade0[2];
extern Block4 g_00a6afe0[2];
extern PolyFT4 g_00a704c0[2][3];
extern int g_004c6334;

extern void __fastcall fn_457100(PolyFT4 *p);
extern int __fastcall fn_457590(PolyFT4 *p, int abe, int a, int b);
extern void __fastcall fn_457660(PolyFT4 *p, int abe);
extern void __fastcall fn_403a90(void);
extern void __fastcall fn_403b90(void);

void __fastcall t_403bf0(void)
{
    int i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 256; j++) {
            fn_457100(&g_00a6b120[i].e[j]);
            g_00a6b120[i].e[j].tpage = (u16)fn_457590(0, 1, 0x380, 0);
            g_00a6b120[i].e[j].clut = 0x40e0;
            fn_457660(&g_00a6b120[i].e[j], 1);
        }
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            fn_457100(&g_00a6afe0[i].e[j]);
            fn_457100(&g_00a6ade0[i].e[j]);
            fn_457660(&g_00a6ade0[i].e[j], 1);
            g_00a6ade0[i].e[j].tpage = (u16)fn_457590(0, 1, 0x380, 0);
            g_00a6ade0[i].e[j].clut = 0x4120;
        }
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            PolyFT4 *p = &g_00a6ade0[i].e[j * 2];
            p[0].u0 = 0x00;
            p[0].v0 = 0xc0;
            p[0].u1 = 0x3f;
            p[0].v1 = 0xc0;
            p[0].u2 = 0x00;
            p[0].v2 = 0xcf;
            p[0].u3 = 0x3f;
            p[0].v3 = 0xcf;
            p[1].u0 = 0x00;
            p[1].v0 = 0xcf;
            p[1].u1 = 0x3f;
            p[1].v1 = 0xcf;
            p[1].u2 = 0x00;
            p[1].v2 = 0xc0;
            p[1].u3 = 0x3f;
            p[1].v3 = 0xc0;
        }
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            fn_457100(&g_00a704c0[i][j]);
            g_00a704c0[i][j].tpage = (u16)fn_457590(0, 1, 0x380, 0);
            g_00a704c0[i][j].clut = 0x4160;
            fn_457660(&g_00a704c0[i][j], 1);
            g_00a704c0[i][j].u0 = 0x40;
            g_00a704c0[i][j].v0 = 0xc0;
            g_00a704c0[i][j].u1 = 0x44;
            g_00a704c0[i][j].v1 = 0xc0;
            g_00a704c0[i][j].u2 = 0x40;
            g_00a704c0[i][j].v2 = 0xdf;
            g_00a704c0[i][j].u3 = 0x44;
            g_00a704c0[i][j].v3 = 0xdf;
        }
    }

    g_004c6334 = 13;
    fn_403a90();
    fn_403b90();
}
