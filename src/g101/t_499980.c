/*
 * probes/r_499980/cand.c -- Clean C reconstruction of 0x00499980 (317 B code / 320 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499980..0x00499ac0 (TU 101, GAME).
 * - Semantics: libjpeg int_downsample (jcsample.c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 320/320 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef unsigned int JDIMENSION;

typedef struct CompInfo {
    unsigned char pad00[0x08];
    int h_samp_factor;          /* +0x08 */
    int v_samp_factor;          /* +0x0c */
    unsigned char pad10[0x0c];
    JDIMENSION width_in_blocks; /* +0x1c */
} CompInfo;

typedef struct CInfo {
    unsigned char pad00[0x18];
    JDIMENSION image_width;     /* +0x18 */
    unsigned char pad1c[0xe0 - 0x1c];
    int max_h_samp_factor;      /* +0xe0 */
    int max_v_samp_factor;      /* +0xe4 */
} CInfo;

extern void __fastcall fn_499ac0(JSAMPARRAY image_data, int num_rows,
                                 JDIMENSION input_cols, JDIMENSION output_cols);

void __fastcall t_499980(CInfo *cinfo, CompInfo *compptr,
                         JSAMPARRAY input_data, JSAMPARRAY output_data)
{
    int inrow, outrow, h_expand, v_expand, num_pix, num_pix2, h, v;
    JDIMENSION outcol, outcol_h;
    JDIMENSION output_cols = compptr->width_in_blocks * 8;
    JSAMPROW inptr, outptr;
    long outvalue;

    h_expand = cinfo->max_h_samp_factor / compptr->h_samp_factor;
    v_expand = cinfo->max_v_samp_factor / compptr->v_samp_factor;
    num_pix = h_expand * v_expand;
    num_pix2 = num_pix / 2;

    fn_499ac0(input_data, cinfo->max_v_samp_factor,
              cinfo->image_width, output_cols * h_expand);

    inrow = 0;
    for (outrow = 0; outrow < compptr->v_samp_factor; outrow++) {
        outptr = output_data[outrow];
        for (outcol = 0, outcol_h = 0; outcol < output_cols;
             outcol++, outcol_h += h_expand) {
            outvalue = 0;
            for (v = 0; v < v_expand; v++) {
                inptr = input_data[inrow + v] + outcol_h;
                for (h = 0; h < h_expand; h++) {
                    outvalue += (long)(*inptr++);
                }
            }
            *outptr++ = (JSAMPLE)((outvalue + num_pix2) / num_pix);
        }
        inrow += v_expand;
    }
}
