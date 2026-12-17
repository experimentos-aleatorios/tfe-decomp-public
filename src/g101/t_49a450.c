/*
 * probes/r_49a450/READABLE.c -- Clean C reconstruction of 0x0049a450 (306 B code / 320 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049a450..0x0049a590 (306 B code / 320 B span, TU 101, GAME).
 * - Semantics: libjpeg rgb_ycc_convert (jccolor.c). Reads num_cols = cinfo->image_width
 *   and ctab = cinfo->cconvert->rgb_ycc_tab (8x256 INT32 lookup table). Loops
 *   for num_rows rows, converting packed 24-bit RGB triplets from *input_buf++
 *   into planar Y, Cb, Cr rows output_buf[0..2][output_row++] via fixed-point
 *   >> 16 table sums.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT PASS (320/320 B, 0 differing), lawcheck
 *   --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#define SCALEBITS 16
#define R_Y_OFF   0
#define G_Y_OFF   256
#define B_Y_OFF   512
#define R_CB_OFF  768
#define G_CB_OFF  1024
#define B_CB_OFF  1280
#define R_CR_OFF  B_CB_OFF
#define G_CR_OFF  1536
#define B_CR_OFF  1792

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE;
typedef unsigned int JDIMENSION;

typedef struct ColorConv {
    unsigned char pad00[0x08];
    long *rgb_ycc_tab;       /* +0x08 */
} ColorConv;

typedef struct CInfo {
    unsigned char pad00[0x18];
    JDIMENSION image_width;  /* +0x18 */
    unsigned char pad1C[0x158 - 0x1C];
    ColorConv *cconvert;     /* +0x158 */
} CInfo;

void __fastcall t_49a450(CInfo *cinfo, JSAMPARRAY input_buf,
                         JSAMPIMAGE output_buf, JDIMENSION output_row,
                         int num_rows)
{
    ColorConv *cconvert = cinfo->cconvert;
    register int r, g, b;
    register long *ctab = cconvert->rgb_ycc_tab;
    register JSAMPROW inptr;
    register JSAMPROW outptr0, outptr1, outptr2;
    register JDIMENSION col;
    JDIMENSION num_cols = cinfo->image_width;

    if (--num_rows >= 0) {
        unsigned int rowoff = output_row * 4;
        JDIMENSION cnt = num_rows + 1;
        do {
            inptr = *input_buf++;
            outptr0 = *(JSAMPROW *)((unsigned int)output_buf[0] + rowoff);
            outptr1 = *(JSAMPROW *)((unsigned int)output_buf[1] + rowoff);
            outptr2 = *(JSAMPROW *)((unsigned int)output_buf[2] + rowoff);
            rowoff += 4;
            for (col = 0; col < num_cols; col++) {
                r = inptr[0];
                g = inptr[1];
                b = inptr[2];
                inptr += 3;
                outptr0[col] = (JSAMPLE)((ctab[r + R_Y_OFF] + ctab[g + G_Y_OFF] + ctab[b + B_Y_OFF]) >> SCALEBITS);
                outptr1[col] = (JSAMPLE)((ctab[r + R_CB_OFF] + ctab[g + G_CB_OFF] + ctab[b + B_CB_OFF]) >> SCALEBITS);
                outptr2[col] = (JSAMPLE)((ctab[r + R_CR_OFF] + ctab[g + G_CR_OFF] + ctab[b + B_CR_OFF]) >> SCALEBITS);
            }
        } while (--cnt != 0);
    }
}
