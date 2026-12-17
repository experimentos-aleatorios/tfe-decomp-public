/*
 * probes/r_497230/READABLE.c -- Clean C reconstruction of 0x00497230 (485 B code / 496 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497230..0x00497420 (TU 101, GAME).
 * - Semantics: compress_output(cinfo, input_buf) from IJG libjpeg jccoefct.c.
 *   Maps one iMCU row of virtual coefficient block arrays for all components in
 *   the current scan, packs each MCU's blocks into coef->MCU_buffer[], invokes
 *   cinfo->entropy->encode_mcu, suspends cleanly on output-buffer stall, or
 *   advances iMCU_row_num and calls start_iMCU_row (fn_496d40) on row completion.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 496/496 B (485 B code), 0 differing bytes, 1 reloc exact,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef short JCOEF;
typedef JCOEF JBLOCK[64];
typedef JBLOCK *JBLOCKROW;
typedef JBLOCKROW *JBLOCKARRAY;

typedef struct CompInfo {
    int component_id;           /* 0x00 */
    int component_index;        /* 0x04 */
    int h_samp_factor;          /* 0x08 */
    int v_samp_factor;          /* 0x0c */
    int pad10[9];               /* 0x10..0x33 */
    int MCU_width;              /* 0x34 */
    int MCU_height;             /* 0x38 */
} CompInfo;

typedef struct Coef {
    void *start_pass;
    void *compress_data;
    int iMCU_row_num;           /* 0x08 */
    unsigned int MCU_ctr;       /* 0x0c */
    int MCU_vert_offset;        /* 0x10 */
    int MCU_rows_per_iMCU_row;  /* 0x14 */
    JBLOCKROW MCU_buffer[10];   /* 0x18 */
    void *whole_image[10];      /* 0x40 */
} Coef;

typedef struct MemMgr {
    int pad0[8];                /* 0x00..0x1f */
    JBLOCKARRAY (__fastcall *access_virt_barray)(void *cinfo, void *ptr, unsigned int start_row, unsigned int num_rows, int writable); /* 0x20 */
} MemMgr;

typedef struct Entropy {
    int pad0;                   /* 0x00 */
    int (__fastcall *encode_mcu)(void *cinfo, JBLOCKROW *MCU_buffer); /* 0x04 */
} Entropy;

typedef struct CInfo {
    int pad0;                   /* 0x00 */
    MemMgr *mem;                /* 0x04 */
    int pad8[0x39];             /* 0x08..0xeb */
    int comps_in_scan;          /* 0xec */
    CompInfo *cur_comp_info[4]; /* 0xf0 */
    unsigned int MCUs_per_row;  /* 0x100 */
    int pad104[0x13];           /* 0x104..0x14f */
    Coef *coef;                 /* 0x150 */
    int pad154[4];              /* 0x154..0x163 */
    Entropy *entropy;           /* 0x164 */
} CInfo;

extern void __fastcall fn_496d40(CInfo *cinfo);

int __fastcall t_497230(CInfo *cinfo)
{
    Coef *coef = cinfo->coef;
    unsigned int MCU_col_num, start_col;
    int blkn, ci, xindex, yindex, yoffset;
    JBLOCKARRAY buffer[4];
    JBLOCKROW buffer_ptr;
    CompInfo *compptr;

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        compptr = cinfo->cur_comp_info[ci];
        buffer[ci] = cinfo->mem->access_virt_barray(
            cinfo,
            coef->whole_image[compptr->component_index],
            coef->iMCU_row_num * compptr->v_samp_factor,
            compptr->v_samp_factor,
            0);
    }

    for (yoffset = coef->MCU_vert_offset; yoffset < coef->MCU_rows_per_iMCU_row; yoffset++) {
        for (MCU_col_num = coef->MCU_ctr; MCU_col_num < cinfo->MCUs_per_row; MCU_col_num++) {
            blkn = 0;
            for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
                compptr = cinfo->cur_comp_info[ci];
                start_col = MCU_col_num * compptr->MCU_width;
                for (yindex = 0; yindex < compptr->MCU_height; yindex++) {
                    buffer_ptr = buffer[ci][yindex + yoffset] + start_col;
                    for (xindex = 0; xindex < compptr->MCU_width; xindex++) {
                        coef->MCU_buffer[blkn++] = buffer_ptr++;
                    }
                }
            }
            if (!cinfo->entropy->encode_mcu(cinfo, coef->MCU_buffer)) {
                coef->MCU_vert_offset = yoffset;
                coef->MCU_ctr = MCU_col_num;
                return 0;
            }
        }
        coef->MCU_ctr = 0;
    }

    coef->iMCU_row_num++;
    fn_496d40(cinfo);
    return 1;
}
