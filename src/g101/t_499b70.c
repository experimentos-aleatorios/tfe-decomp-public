/*
 * probes/r_499b70/cand.c -- Clean C reconstruction of 0x00499b70 (168 B code / 176 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499b70..0x00499c20 (TU 101, GAME).
 * - Semantics: libjpeg h2v1_downsample (jcsample.c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef unsigned int JDIMENSION;

typedef struct CompInfo {
    unsigned char pad00[0x0c];
    int v_samp_factor;          /* +0x0c */
    unsigned char pad10[0x0c];
    JDIMENSION width_in_blocks; /* +0x1c */
} CompInfo;

typedef struct CInfo {
    unsigned char pad00[0x18];
    JDIMENSION image_width;     /* +0x18 */
    unsigned char pad1c[0xe4 - 0x1c];
    int max_v_samp_factor;      /* +0xe4 */
} CInfo;

extern void __fastcall fn_499ac0(JSAMPARRAY image_data, int num_rows,
                                 JDIMENSION input_cols, JDIMENSION output_cols);

void __fastcall t_499b70(CInfo *cinfo, CompInfo *compptr,
                         JSAMPARRAY input_data, JSAMPARRAY output_data)
{
    int outrow;
    JDIMENSION outcol;
    JDIMENSION output_cols = compptr->width_in_blocks * 8;
    register JSAMPROW inptr, outptr;
    register int bias;

    fn_499ac0(input_data, cinfo->max_v_samp_factor,
              cinfo->image_width, output_cols * 2);

    for (outrow = 0; outrow < compptr->v_samp_factor; outrow++) {
        outptr = output_data[outrow];
        inptr = input_data[outrow];
        bias = 0;
        for (outcol = 0; outcol < output_cols; outcol++) {
            *outptr++ = (JSAMPLE)(((int)*inptr + (int)inptr[1] + bias) >> 1);
            bias ^= 1;
            inptr += 2;
        }
    }
}
