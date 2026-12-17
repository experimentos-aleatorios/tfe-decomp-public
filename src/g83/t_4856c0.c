/*
 * src/g83/t_4856c0.c -- Clean C reconstruction of PC.EXE 0x004856c0 (TU 83, 4240 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004856c0..0x00486750 (TU 83, GAME, 4240 B code / 4240 B span, 71 relocs).
 * - Semantics: block decode driver of an interleaved frame decoder. Two 8-bit
 *   scale factors are pulled from the bit stream, block counts are derived from
 *   the context dimensions, and the block grid is walked. Per block a 2-bit
 *   selector plus four 4-bit values are read, expanded into two 32-entry
 *   dequantisation tables, and three source planes are combined through
 *   g_004c1aa8 / g_00a8448c before a run of transform helper calls.
 * - Calling convention: __fastcall (ecx = ctx, edx = bit stream state),
 *   three stack arguments (three source planes), ret 0xc.
 * - C2.EXE Inverse-Equation Breakthrough (wibo_c2dbg Pass-25/28 MRI):
 *   1. Branch 1 `do { pix = rowDq.rowOff + colBase * 2; } while (0);` breaks the 1-tuple
 *      Pass-25 overlap between `ctx` and `dst` (`ebp`), preventing `ctx` from shrinking to
 *      1 available callee-save reg and firing `ANTI_SPILL(ebx, +2000)` on `s3` in Branch 2.
 *   2. Branch 2 `do { cb2 = colBase * 2; } while (0);` (+1 to `pr_hdr`) and
 *      `do { odd = hdr.rowStride & 1; } while (0);` (+1 to `pr_post`) plus unwrapped `t20`
 *      (+1 to `pr_post`) raise `prio(colBase)` from 528 to 592 > `prio(gi)` = 576 with st=0.
 *   3. Exact 0x459eb7 Pass-28 inverse solver groups `{rowOff, t40, t44}` and `{h, rowStride}`
 *      (21/26 locals remain pure scalars, 0 macros), landing 434/434 `[esp+]` slots identically.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (4240/4240 B, differing=0, 71/71 relocs), 0 /W3 /WX warnings,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <windows.h>
typedef struct Ctx {
    int field_00;               /* +0x00 */
    int field_04;               /* +0x04 */
    int field_08;               /* +0x08 */
    unsigned char *field_0c;    /* +0x0c */
    char pad10[0x1c];           /* +0x10 */
    int field_2c;               /* +0x2c */
} Ctx;

extern unsigned int g_004c1aa8[];
extern unsigned int *g_00a8448c;

extern void __fastcall fn_485660(unsigned char **bitbuf, unsigned int *mask,
                                 unsigned int *out, unsigned int count);
extern void * __fastcall fn_45e770(void *self);
extern int __fastcall fn_45e7e0(void *self);
extern void __fastcall fn_486750(unsigned int n, unsigned int sh1,
    unsigned int sh2, unsigned int sh3, unsigned char *s2,
    unsigned char *s3, unsigned char *s1, unsigned int *out_s,
    unsigned int *out_a, unsigned int *out_b, unsigned int *out_w,
    unsigned int *out_d, unsigned int *tblA, unsigned int *tblB);
extern void __fastcall fn_486870(unsigned int sh1, unsigned int sh2,
    unsigned int sh3, unsigned char *s2, unsigned char *s3,
    unsigned char *s1, unsigned int *out_s, unsigned int *out_a,
    unsigned int *out_b, unsigned int *out_w, unsigned int *out_d,
    unsigned int *tblA, unsigned int *tblB);

void __fastcall t_4856c0(Ctx *ctx, unsigned char *bits, unsigned char *p1,
                        unsigned char *p2, unsigned char *p3)
{
    unsigned int t10;
    unsigned int t14;
    unsigned int t18;
    unsigned int t1c;
    int t20;
    int cnt;
    int width;
    int row;
    int v28;
    unsigned int mask;
    unsigned char *bs;
    int col;
    unsigned int t38;
    unsigned int t48;
    int v50;
    unsigned int t64;
    int v;
    int stride;
    unsigned int tbl70[32];
    unsigned int tblF0[32];
    unsigned char *dst;
    unsigned char *s3, *s2, *s1;
    int i, colBase, base, bi, gi, val;
    struct { int rowOff; unsigned int t40; unsigned int t44; } rowDq;
    struct { int h; int rowStride; } hdr;
    int kind;

    kind = ctx->field_2c;
    bs = bits;
    mask = 1;
    fn_485660(&bs, &mask, (unsigned int *)&v50, 8);
    fn_485660(&bs, &mask, (unsigned int *)&v28, 8);
    fn_45e770(ctx);
    hdr.h = ctx->field_04 / v50;
    v = ctx->field_08 / v28;
    width = ctx->field_00;
    stride = v28 * width;

    if (kind == 16) {
        row = 0;
        if (v > 0) {
            rowDq.rowOff = 0;
            do {
                hdr.rowStride = v28 * row;
                col = 0;
                if (hdr.h > 0) {
                    do {
                        colBase = v50 * col;
                        { int pix; do { pix = rowDq.rowOff + colBase * 2; } while (0); dst = ctx->field_0c + pix; }
                        fn_485660(&bs, &mask, &t64, 2);
                        fn_485660(&bs, &mask, (unsigned int *)&rowDq.t40, 4);
                        fn_485660(&bs, &mask, (unsigned int *)&rowDq.t44, 4);
                        fn_485660(&bs, &mask, (unsigned int *)&t38, 4);
                        fn_485660(&bs, &mask, (unsigned int *)&t48, 4);
                        t38 = t38 * 2;
                        t48 = t48 * 2;
                        rowDq.t40 = rowDq.t40 * 4;
                        rowDq.t44 = rowDq.t44 * 4;
                        gi = 0;
                        bi = 0;
                        for (i = 0; i < 32; i++) {
                            val = bi / 32 + t38;
                            bi += rowDq.t40;
                            if (val > 31)
                                val = 31;
                            tblF0[i] = val - 16;
                            val = gi / 32 + t48;
                            gi += rowDq.t44;
                            if (val > 31)
                                val = 31;
                            tbl70[i] = val - 16;
                        }
                        t20 = 0;
                        base = (hdr.rowStride & 1) + (((hdr.rowStride >> 1) * 320 + colBase) * 2);
                        s2 = p1 + base;
                        s3 = p2 + base;
                        s1 = p3 + base;
                        switch (t64) {
                        case 2:
                            if ((int)v28 > 0) {
                                cnt = v28;
                                do {
                                    t10 = s1[0];
                                    t14 = g_004c1aa8[tblF0[t10] + s3[0]];
                                    t1c = g_004c1aa8[tbl70[t10] + s2[0]];
                                    t18 = g_00a8448c[(((t10 << 5) | t1c) << 6) | t14];
                                    t10 = s1[2];
                                    t14 = g_004c1aa8[tblF0[t10] + s3[2]];
                                    t1c = g_004c1aa8[tbl70[t10] + s2[2]];
                                    t18 += g_00a8448c[(((t10 << 5) | t1c) << 6) | t14] << 16;
                                    *(unsigned int *)dst = t18;
                                    fn_486750(1, 11, 0, 6, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(2, 11, 0, 6, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(3, 11, 0, 6, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(4, 11, 0, 6, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(5, 11, 0, 6, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(6, 11, 0, 6, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(7, 11, 0, 6, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(8, 11, 0, 6, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(9, 11, 0, 6, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    dst += width;
                                    if (t20) {
                                        s2 += 0x27f;
                                        s3 += 0x27f;
                                        s1 += 0x27f;
                                    } else {
                                        s2++;
                                        s3++;
                                        s1++;
                                    }
                                    t20 ^= 1;
                                    cnt--;
                                } while (cnt != 0);
                            }
                            break;
                        case 1:
                            if ((int)v28 > 0) {
                                cnt = v28;
                                do {
                                    t10 = s1[0];
                                    t14 = g_004c1aa8[tblF0[t10] + s3[0]];
                                    t1c = g_004c1aa8[tbl70[t10] + s2[0]];
                                    t18 = g_00a8448c[(((t14 << 5) | t10) << 6) | t1c];
                                    t10 = s1[2];
                                    t14 = g_004c1aa8[tblF0[t10] + s3[2]];
                                    t1c = g_004c1aa8[tbl70[t10] + s2[2]];
                                    t18 += g_00a8448c[(((t14 << 5) | t10) << 6) | t1c] << 16;
                                    *(unsigned int *)dst = t18;
                                    fn_486750(1, 6, 11, 0, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(2, 6, 11, 0, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(3, 6, 11, 0, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(4, 6, 11, 0, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(5, 6, 11, 0, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(6, 6, 11, 0, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(7, 6, 11, 0, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(8, 6, 11, 0, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(9, 6, 11, 0, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    dst += width;
                                    if (t20) {
                                        s2 += 0x27f;
                                        s3 += 0x27f;
                                        s1 += 0x27f;
                                    } else {
                                        s2++;
                                        s3++;
                                        s1++;
                                    }
                                    t20 ^= 1;
                                    cnt--;
                                } while (cnt != 0);
                            }
                            break;
                        case 0:
                            if ((int)v28 > 0) {
                                cnt = v28;
                                do {
                                    t10 = s1[0];
                                    t14 = g_004c1aa8[tblF0[t10] + s3[0]];
                                    t1c = g_004c1aa8[tbl70[t10] + s2[0]];
                                    t18 = g_00a8448c[(((t1c << 5) | t14) << 6) | t10];
                                    t10 = s1[2];
                                    t14 = g_004c1aa8[tblF0[t10] + s3[2]];
                                    t1c = g_004c1aa8[tbl70[t10] + s2[2]];
                                    t18 += g_00a8448c[(((t1c << 5) | t14) << 6) | t10] << 16;
                                    *(unsigned int *)dst = t18;
                                    fn_486750(1, 0, 6, 11, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(2, 0, 6, 11, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(3, 0, 6, 11, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(4, 0, 6, 11, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(5, 0, 6, 11, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(6, 0, 6, 11, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(7, 0, 6, 11, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(8, 0, 6, 11, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(9, 0, 6, 11, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    dst += width;
                                    if (t20) {
                                        s2 += 0x27f;
                                        s3 += 0x27f;
                                        s1 += 0x27f;
                                    } else {
                                        s2++;
                                        s3++;
                                        s1++;
                                    }
                                    t20 ^= 1;
                                    cnt--;
                                } while (cnt != 0);
                            }
                            break;
                        }
                        col++;
                    } while (col < hdr.h);
                }
                row++;
                rowDq.rowOff += stride;
            } while (row < v);
        }
    } else {
        row = 0;
        if (v > 0) {
            rowDq.rowOff = 0;
            do {
                hdr.rowStride = v28 * row;
                col = 0;
                if (hdr.h > 0) {
                    do {
                        colBase = v50 * col;
                        { int cb2; do { cb2 = colBase * 2; } while (0); dst = (unsigned char *)(ctx->field_0c + (rowDq.rowOff + cb2)); }
                        fn_485660(&bs, &mask, &t64, 2);
                        fn_485660(&bs, &mask, (unsigned int *)&rowDq.t40, 4);
                        fn_485660(&bs, &mask, (unsigned int *)&rowDq.t44, 4);
                        fn_485660(&bs, &mask, (unsigned int *)&t38, 4);
                        fn_485660(&bs, &mask, (unsigned int *)&t48, 4);
                        t38 = t38 * 2;
                        t48 = t48 * 2;
                        rowDq.t40 = rowDq.t40 * 4;
                        rowDq.t44 = rowDq.t44 * 4;
                        gi = 0;
                        bi = 0;
                        for (i = 0; i < 32; i++) {
                            val = bi / 32 + t38;
                            bi += rowDq.t40;
                            if (val > 31)
                                val = 31;
                            tblF0[i] = val - 16;
                            val = gi / 32 + t48;
                            gi += rowDq.t44;
                            if (val > 31)
                                val = 31;
                            tbl70[i] = val - 16;
                        }
                        t20 = 0;
                        { int odd, hr; hr = hdr.rowStride >> 1; do { odd = hdr.rowStride & 1; } while (0); base = odd + ((hr * 320 + colBase) * 2); }
                        s2 = p1 + base;
                        s3 = p2 + base;
                        s1 = p3 + base;
                        switch (t64) {
                        case 2:
                            if ((int)v28 > 0) {
                                cnt = v28;
                                do {
                                    fn_486870(10, 0, 5, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    dst += width;
                                    if (t20) {
                                        s2 += 0x27f;
                                        s3 += 0x27f;
                                        s1 += 0x27f;
                                    } else {
                                        s2++;
                                        s3++;
                                        s1++;
                                    }
                                    t20 ^= 1;
                                    cnt--;
                                } while (cnt != 0);
                            }
                            break;
                        case 1:
                            if ((int)v28 > 0) {
                                cnt = v28;
                                do {
                                    fn_486870(5, 10, 0, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    dst += width;
                                    if (t20) {
                                        s2 += 0x27f;
                                        s3 += 0x27f;
                                        s1 += 0x27f;
                                    } else {
                                        s2++;
                                        s3++;
                                        s1++;
                                    }
                                    t20 ^= 1;
                                    cnt--;
                                } while (cnt != 0);
                            }
                            break;
                        case 0:
                            if ((int)v28 > 0) {
                                cnt = v28;
                                do {
                                    fn_486750(0, 0, 5, 10, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(1, 0, 5, 10, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(2, 0, 5, 10, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(3, 0, 5, 10, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(4, 0, 5, 10, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(5, 0, 5, 10, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(6, 0, 5, 10, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(7, 0, 5, 10, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(8, 0, 5, 10, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    fn_486750(9, 0, 5, 10, s2, s3, s1, &t10, &t14, &t1c, (unsigned int *)dst, &t18, tblF0, tbl70);
                                    dst += width;
                                    if (t20) {
                                        s2 += 0x27f;
                                        s3 += 0x27f;
                                        s1 += 0x27f;
                                    } else {
                                        s2++;
                                        s3++;
                                        s1++;
                                    }
                                    t20 ^= 1;
                                    cnt--;
                                } while (cnt != 0);
                            }
                            break;
                        }
                        col++;
                    } while (col < hdr.h);
                }
                row++;
                rowDq.rowOff += stride;
            } while (row < v);
        }
    }
    fn_45e7e0(ctx);
}
