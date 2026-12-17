/*
 * probes/r_499c20/READABLE.c -- Clean C reconstruction of 0x00499c20 (215 B code / 224 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499c20..0x00499d00 (TU 101, GAME).
 * - Semantics: h2v2_downsample(cinfo, compptr, input_data, output_data) from IJG
 *   libjpeg jcsample.c. Expands right edge via expand_right_edge (fn_499ac0), then
 *   downsamples 2x2 sample blocks with alternating rounding bias (1/2 via bias ^= 3).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B (215 B code), 0 differing bytes, 1 reloc exact,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <stdio.h>

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef unsigned int JDIMENSION;

typedef struct CompInfo {
    unsigned char pad0[0x0c];
    int v_samp_factor;
    unsigned char pad10[0x0c];
    JDIMENSION width_in_blocks;
} CompInfo;

typedef struct CInfo {
    unsigned char pad0[0x18];
    JDIMENSION image_width;
    unsigned char pad1c[0xc8];
    int max_v_samp_factor;
} CInfo;

extern void __fastcall fn_499ac0(JSAMPARRAY image_data, int num_rows, JDIMENSION input_cols, JDIMENSION output_cols);

void __fastcall t_499c20(CInfo *cinfo, CompInfo *compptr, JSAMPARRAY input_data, JSAMPARRAY output_data)
{
    int inrow, outrow;
    JDIMENSION outcol;
    JDIMENSION output_cols = compptr->width_in_blocks * 8;
    JSAMPROW inptr0, inptr1, outptr;
    int bias;

    fn_499ac0(input_data, cinfo->max_v_samp_factor, cinfo->image_width, output_cols * 2);

    inrow = 0;
    for (outrow = 0; outrow < compptr->v_samp_factor; outrow++) {
        outptr = output_data[outrow];
        inptr0 = input_data[inrow];
        inptr1 = input_data[inrow + 1];
        bias = 1;
        for (outcol = 0; outcol < output_cols; outcol++) {
            *outptr++ = (JSAMPLE)((inptr0[0] + inptr0[1] + inptr1[0] + inptr1[1] + bias) >> 2);
            bias ^= 3;
            inptr0 += 2;
            inptr1 += 2;
        }
        inrow += 2;
    }
}
