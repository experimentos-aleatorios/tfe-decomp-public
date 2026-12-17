/*
 * probes/r_499d00/READABLE.c -- Clean C reconstruction of 0x00499d00 (759 B code / 768 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499d00..0x0049a000 (TU 101, GAME).
 * - Semantics: h2v2_smooth_downsample(cinfo, compptr, input_data, output_data)
 *   from IJG libjpeg jcsample.c. Expands right edge via expand_right_edge (fn_499ac0),
 *   computes memberscale = 16384 - sf*80 and neighscale = sf*16, and applies the
 *   2x2 box + weighted edge/corner neighbor smoothing kernel across first, interior,
 *   and last output columns.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 768/768 B (759 B code), 0 differing bytes, 1 reloc exact,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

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

void __fastcall t_499d00(CInfo *cinfo, CompInfo *compptr,
                         JSAMPARRAY input_data, JSAMPARRAY output_data)
{
    int inrow, outrow;
    JDIMENSION colctr;
    JDIMENSION output_cols = compptr->width_in_blocks * 8;
    register JSAMPROW inptr0, inptr1, above_ptr, below_ptr, outptr;
    long membersum, neighsum, memberscale, neighscale;

    fn_499ac0(input_data - 1, cinfo->max_v_samp_factor + 2,
              cinfo->image_width, output_cols * 2);

    memberscale = 16384L - cinfo->smoothing_factor * 80L;
    neighscale = cinfo->smoothing_factor * 16L;

    inrow = 0;
    for (outrow = 0; outrow < compptr->v_samp_factor; outrow++) {
        outptr = output_data[outrow];
        inptr0 = input_data[inrow];
        inptr1 = input_data[inrow + 1];
        above_ptr = input_data[inrow - 1];
        below_ptr = input_data[inrow + 2];

        /* Special case for first column: pretend column -1 is same as column 0 */
        membersum = *inptr0 + inptr0[1] + *inptr1 + inptr1[1];
        neighsum = *above_ptr + above_ptr[1] + *below_ptr + below_ptr[1] +
                   *inptr0 + inptr0[2] + *inptr1 + inptr1[2];
        neighsum += neighsum;
        neighsum += *above_ptr + above_ptr[2] + *below_ptr + below_ptr[2];
        membersum = membersum * memberscale + neighsum * neighscale;
        *outptr++ = (JSAMPLE)((membersum + 32768) >> 16);
        inptr0 += 2; inptr1 += 2; above_ptr += 2; below_ptr += 2;

        for (colctr = output_cols - 2; colctr > 0; colctr--) {
            membersum = *inptr0 + inptr0[1] + *inptr1 + inptr1[1];
            neighsum = *above_ptr + above_ptr[1] + *below_ptr + below_ptr[1] +
                       inptr0[-1] + inptr0[2] + inptr1[-1] + inptr1[2];
            neighsum += neighsum;
            neighsum += above_ptr[-1] + above_ptr[2] +
                        below_ptr[-1] + below_ptr[2];
            membersum = membersum * memberscale + neighsum * neighscale;
            *outptr++ = (JSAMPLE)((membersum + 32768) >> 16);
            inptr0 += 2; inptr1 += 2; above_ptr += 2; below_ptr += 2;
        }

        /* Special case for last column */
        membersum = *inptr0 + inptr0[1] + *inptr1 + inptr1[1];
        neighsum = *above_ptr + above_ptr[1] + *below_ptr + below_ptr[1] +
                   inptr0[-1] + inptr0[1] + inptr1[-1] + inptr1[1];
        neighsum += neighsum;
        neighsum += above_ptr[-1] + above_ptr[1] +
                    below_ptr[-1] + below_ptr[1];
        membersum = membersum * memberscale + neighsum * neighscale;
        *outptr = (JSAMPLE)((membersum + 32768) >> 16);

        inrow += 2;
    }
}
