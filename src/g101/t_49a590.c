/*
 * src/g101/t_49a590.c -- Clean C reconstruction of 0x0049a590 (176 B code / 176 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049a590..0x0049a640 (176 B code / 176 B span, TU 101, GAME).
 * - Semantics: IJG libjpeg jccolor.c rgb_gray_convert (extracted from 2-function span
 *   0x0049a590..0x0049a7b0; t_49a640 cmyk_ycck_convert remains in probes/r_49a590/DRAFT.c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: coffobj compare_masked (0 diff) + lawcheck --strict-code + 1-byte flip plant.
 */

#define R_Y_OFF   0
#define G_Y_OFF   256
#define B_Y_OFF   512
#define SCALEBITS 16

typedef struct CConvert49A590 {
    unsigned char pad0[8];
    long *rgb_ycc_tab;        /* +0x08 */
} CConvert49A590;

typedef struct CInfo49A590 {
    unsigned char pad0[0x18];
    unsigned int image_width; /* +0x18 */
    unsigned char pad1c[0x158 - 0x1c];
    CConvert49A590 *cconvert; /* +0x158 */
} CInfo49A590;

void __fastcall t_49a590(CInfo49A590 *cinfo, unsigned char **input_buf,
                         unsigned char ***output_buf, unsigned int output_row,
                         int num_rows)
{
    CConvert49A590 *cconvert = cinfo->cconvert;
    int r, g, b;
    long *ctab = cconvert->rgb_ycc_tab;
    unsigned char *inptr;
    unsigned char *outptr;
    unsigned int col;
    unsigned int num_cols = cinfo->image_width;

    while (--num_rows >= 0) {
        inptr = *input_buf++;
        outptr = output_buf[0][output_row];
        output_row++;
        for (col = 0; col < num_cols; col++) {
            r = inptr[0];
            g = inptr[1];
            b = inptr[2];
            inptr += 3;
            outptr[col] = (unsigned char)((ctab[r + R_Y_OFF] + ctab[g + G_Y_OFF] + ctab[b + B_Y_OFF]) >> SCALEBITS);
        }
    }
}
