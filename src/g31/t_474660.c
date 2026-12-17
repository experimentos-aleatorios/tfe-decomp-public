#include <windows.h>
/* PORT NOTES:
 * Target: PC.EXE VA 0x00474660..0x0047499f (832 B span, TU 31, GAME).
 * __fastcall(dst=ecx, src=edx), 7 stack args, ret 0x1c.  FPO frame 0x28.
 * Palette-mapped rectangle blit (twin of t_474350).  The ecx surface is the
 * pixel source; its 8-bit pixels are expanded through the R/B table
 * g_004bc768 and the G table g_004bcf68, with ordered-dither thresholds
 * g_004bc6e8/g_004bc728 picked by row phase.  Output is 16-bit 5-6-5 to the
 * edx surface; modeFlag (field2c 0x800/0x1000/0x2000) selects the packing
 * order.  Source stride in bytes is field1c / 8.
 */

typedef struct Bmap {
    int stride;            /* +0x00 */
    int field04;           /* +0x04 */
    int field08;           /* +0x08 */
    unsigned char *base;   /* +0x0c */
    int field10;           /* +0x10 */
    int field14;           /* +0x14 */
    int field18;           /* +0x18 */
    int field1c;           /* +0x1c */
    int field20;           /* +0x20 */
    int field24;           /* +0x24 */
    int field28;           /* +0x28 */
    int field2c;           /* +0x2c */
} Bmap;

extern void __fastcall fn_45e770(Bmap *self);
extern void __fastcall fn_45e7e0(Bmap *self);
extern unsigned int g_004bc6e8[];
extern unsigned int g_004bc6ec[];
extern unsigned int g_004bc728[];
extern unsigned int g_004bc72c[];
extern unsigned int g_004bc768[];
extern unsigned int g_004bcb68[];
extern unsigned int g_004bcf68[];
extern unsigned int g_004bd368[];

int __fastcall t_474660(Bmap *dst, Bmap *src,
                        int x0, int y0, int x1, int y1,
                        int dstX, int dstY, int unused)
{
    int modeFlag = 0;
    int strideShift;
    int width, height, halfWidth, oddWidth;
    unsigned int tblBase;
    unsigned int p;
    unsigned char *srcRow, *dstRow, *dstPtr, *srcPix;
    int row, col, pairIndex;

    (void)unused;

    if (dst->field2c == 0x800 || dst->field2c == 0x1000 || dst->field2c == 0x2000)
        modeFlag = 1;

    strideShift = dst->field1c / 8;
    width = x1 - x0 + 1;
    height = y1 - y0 + 1;
    halfWidth = width >> 1;
    oddWidth = width & 1;

    fn_45e770(dst);
    fn_45e770(src);

    srcRow = dst->base + strideShift * x0 + dst->stride * y0;
    dstRow = src->base + src->stride * dstY + dstX * 2;

    for (row = 0; row < height; row++) {
        dstPtr = dstRow;
        srcPix = srcRow;
        tblBase = (row & 3) << 2;
        for (col = 0; col < halfWidth; col++) {
            unsigned int tbl, t, c0, c1, c2, out0, out1, idx;

            p = *(unsigned int *)srcPix;
            srcPix += strideShift;
            tbl = tblBase + (col & 1) * 2;
            pairIndex = tbl;

            t = g_004bc6e8[tbl];
            idx = (p >> 16) & 0xff;
            c0 = g_004bc768[idx];
            if ((int)g_004bcb68[idx] > (int)t) c0++;
            idx = (p >> 8) & 0xff;
            c1 = g_004bcf68[idx];
            if ((int)g_004bd368[idx] > (int)g_004bc728[tbl]) c1++;
            idx = p & 0xff;
            c2 = g_004bc768[idx];
            if ((int)g_004bcb68[idx] > (int)t) c2++;
            if (modeFlag) {
                out0 = c2; out0 = (out0 << 6) | c1; out0 = (out0 << 5) | c0;
            } else {
                out0 = c0; out0 = (out0 << 6) | c1; out0 = (out0 << 5) | c2;
            }

            p = *(unsigned int *)srcPix;
            srcPix += strideShift;
            t = g_004bc6ec[tbl];
            idx = (p >> 16) & 0xff;
            c0 = g_004bc768[idx];
            if ((int)g_004bcb68[idx] > (int)t) c0++;
            idx = (p >> 8) & 0xff;
            c1 = g_004bcf68[idx];
            if ((int)g_004bd368[idx] > (int)g_004bc72c[tbl]) c1++;
            idx = p & 0xff;
            c2 = g_004bc768[idx];
            if ((int)g_004bcb68[idx] > (int)t) c2++;
            if (modeFlag) {
                out1 = c2; out1 = (out1 << 6) | c1; out1 = (out1 << 5) | c0;
                *(unsigned int *)dstPtr = (out1 << 16) | out0;
                dstPtr += 4;
            } else {
                out1 = c0; out1 = (out1 << 6) | c1; out1 = (out1 << 5) | c2;
                *(unsigned int *)dstPtr = (out1 << 16) | out0;
                dstPtr += 4;
            }
        }
        if (oddWidth) {
            unsigned int t, c0, c1, c2, out, idx;

            p = *(unsigned int *)srcPix;
            idx = (p >> 16) & 0xff;
            c0 = g_004bc768[idx];
            t = g_004bc6e8[pairIndex];
            if ((int)g_004bcb68[idx] > (int)t) c0++;
            idx = (p >> 8) & 0xff;
            c1 = g_004bcf68[idx];
            if ((int)g_004bd368[idx] > (int)g_004bc728[pairIndex]) c1++;
            idx = p & 0xff;
            c2 = g_004bc768[idx];
            if ((int)g_004bcb68[idx] > (int)t) c2++;
            if (modeFlag) {
                out = c2; out = (out << 6) | c1; out = (out << 5) | c0;
                *(unsigned short *)dstPtr = out;
            } else {
                out = c0; out = (out << 6) | c1; out = (out << 5) | c2;
                *(unsigned short *)dstPtr = out;
            }
        }
        dstRow += src->stride;
        srcRow += dst->stride;
    }
    fn_45e7e0(dst);
    fn_45e7e0(src);
    return 1;
}
