/*
 * probes/r_49a000/cand.c -- Clean C reconstruction of 0x0049a000 (414 B code / 416 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049a000..0x0049a1a0 (TU 101, GAME).
 * - Semantics: libjpeg fullsize_smooth_downsample (jcsample.c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 416/416 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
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
    unsigned char pad1c[0xb8 - 0x1c];
    int smoothing_factor;       /* +0xb8 */
    unsigned char padbc[0xe4 - 0xbc];
    int max_v_samp_factor;      /* +0xe4 */
} CInfo;

extern void __fastcall fn_499ac0(JSAMPARRAY image_data, int num_rows,
                                 JDIMENSION input_cols, JDIMENSION output_cols);

void __fastcall t_49a000(CInfo *cinfo, CompInfo *compptr,
                         JSAMPARRAY input_data, JSAMPARRAY output_data)
{
    int outrow;
    JDIMENSION colctr;
    JDIMENSION output_cols = compptr->width_in_blocks * 8;
    register JSAMPROW inptr, above_ptr, below_ptr;
    JSAMPROW outptr;
    long membersum, neighsum, memberscale, neighscale;
    int colsum, lastcolsum, nextcolsum;

    fn_499ac0(input_data - 1, cinfo->max_v_samp_factor + 2,
              cinfo->image_width, output_cols);

    memberscale = 65536L - cinfo->smoothing_factor * 512L;
    neighscale = cinfo->smoothing_factor * 64L;

    for (outrow = 0; outrow < compptr->v_samp_factor; outrow++) {
        outptr = output_data[outrow];
        above_ptr = input_data[outrow - 1];
        below_ptr = input_data[outrow + 1];
        inptr = input_data[outrow];

        membersum = *inptr;
        colsum = *above_ptr + *below_ptr + membersum;
        below_ptr++;
        above_ptr++;
        inptr++;
        nextcolsum = *above_ptr + *below_ptr + *inptr;
        neighsum = colsum + (colsum - membersum) + nextcolsum;
        *outptr++ = (JSAMPLE)((membersum * memberscale + neighsum * neighscale + 0x8000L) >> 16);
        lastcolsum = colsum;
        colsum = nextcolsum;

        for (colctr = output_cols - 2; colctr > 0; colctr--) {
            membersum = *inptr;
            inptr++;
            above_ptr++;
            below_ptr++;
            nextcolsum = *above_ptr + *below_ptr + *inptr;
            neighsum = lastcolsum + (colsum - membersum) + nextcolsum;
            *outptr++ = (JSAMPLE)((membersum * memberscale + neighsum * neighscale + 0x8000L) >> 16);
            lastcolsum = colsum;
            colsum = nextcolsum;
        }

        membersum = *inptr;
        neighsum = lastcolsum + (colsum - membersum) + colsum;
        *outptr = (JSAMPLE)((membersum * memberscale + neighsum * neighscale + 0x8000L) >> 16);
    }
}
