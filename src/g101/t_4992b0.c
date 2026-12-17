/*
 * probes/r_4992b0/READABLE.c -- Clean C reconstruction of 0x004992b0 (376 B code / 384 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004992b0..0x00499430 (TU 101, GAME).
 * - Semantics: pre_process_data(cinfo, input_buf, in_row_ctr, in_rows_avail,
 *   output_buf, out_row_group_ctr, out_row_groups_avail) from IJG libjpeg jcprepct.c.
 *   Color-converts input rows into color_buf, pads bottom edge via expand_bottom_edge
 *   (fn_499430) on final image rows, invokes downsampler, and pads remaining output
 *   row groups at bottom of image.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 384/384 B (376 B code), 0 differing bytes, 2 relocs exact,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <windows.h>

typedef struct CInfo CInfo;
typedef struct PrepCtrl PrepCtrl;
typedef struct CompInfo CompInfo;

typedef struct ColorConvert {
    unsigned int pad0;
    void (__fastcall *color_convert)(CInfo *cinfo, int *input_buf, int *output_buf, int output_row, unsigned int num_rows);
} ColorConvert;

typedef struct Downsample {
    unsigned int pad0;
    void (__fastcall *downsample)(CInfo *cinfo, int *input_buf, int in_row_index, unsigned int *output_buf, unsigned int out_row_group_index);
} Downsample;

struct PrepCtrl {
    unsigned char pad00[8];
    int color_buf[10];
    int rows_to_go;
    int next_buf_row;
};

struct CompInfo {
    unsigned char pad00[0xc];
    int v_samp_factor;
    unsigned char pad10[0xc];
    int width_in_blocks;
    unsigned char pad20[0x34];
};

struct CInfo {
    unsigned char pad00[0x18];
    int image_width;
    unsigned char pad1c[0x14];
    int num_components_pad;
    int num_components;
    unsigned char pad38[4];
    CompInfo *comp_info;
    unsigned char pad40[0xa4];
    int max_v_samp_factor;
    unsigned char pad_e8[0x64];
    PrepCtrl *prep;
    unsigned char pad150[8];
    ColorConvert *cconvert;
    Downsample *downsample;
};

extern void __fastcall fn_499430(int image_data, int num_cols, int input_rows, int output_rows);

void __fastcall t_4992b0(CInfo *cinfo, int *input_buf, unsigned int *in_row_ctr, unsigned int in_rows_avail,
                         unsigned int *output_buf, unsigned int *out_row_group_ctr, unsigned int out_row_groups_avail)
{
    PrepCtrl *prep = cinfo->prep;
    unsigned int numrows, inrows;
    int ci;

    while (*in_row_ctr < in_rows_avail && *out_row_group_ctr < out_row_groups_avail) {
        inrows = in_rows_avail - *in_row_ctr;
        numrows = cinfo->max_v_samp_factor - prep->next_buf_row;
        if (numrows >= inrows)
            numrows = inrows;
        cinfo->cconvert->color_convert(cinfo, input_buf + *in_row_ctr, prep->color_buf, prep->next_buf_row, numrows);
        *in_row_ctr += numrows;
        prep->next_buf_row += numrows;
        prep->rows_to_go -= numrows;
        if (prep->rows_to_go == 0 && prep->next_buf_row < cinfo->max_v_samp_factor) {
            for (ci = 0; ci < cinfo->num_components; ci++)
                fn_499430(prep->color_buf[ci], cinfo->image_width, prep->next_buf_row, cinfo->max_v_samp_factor);
            prep->next_buf_row = cinfo->max_v_samp_factor;
        }
        if (prep->next_buf_row == cinfo->max_v_samp_factor) {
            cinfo->downsample->downsample(cinfo, prep->color_buf, 0, output_buf, *out_row_group_ctr);
            prep->next_buf_row = 0;
            (*out_row_group_ctr)++;
        }
        if (prep->rows_to_go == 0 && *out_row_group_ctr < out_row_groups_avail) {
            CompInfo *compptr;
            for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
                fn_499430(output_buf[ci], compptr->width_in_blocks * 8,
                          (int)((*out_row_group_ctr) * compptr->v_samp_factor),
                          (int)(out_row_groups_avail * compptr->v_samp_factor));
            }
            *out_row_group_ctr = out_row_groups_avail;
            return;
        }
    }
}
