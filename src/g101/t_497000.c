#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * probes/r_497000/DRAFT.c -- Clean C reconstruction of 0x00497000 (559 B code / 560 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497000..0x00497230 (TU 101, GAME).
 * - Semantics: compress_first_pass(cinfo, input_buf) from IJG libjpeg jccoefct.c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Status: DRAFT (560/560 B span, 559 B code, 3 relocs ok, lawcheck --strict-code CLEAN;
 *   differing=1 at +0x1a9: `mov si,WORD PTR [ecx+edi*1-0x80]` (39) vs PC.EXE
 *   `mov si,WORD PTR [edi+ecx*1-0x80]` (0f) SIB base/index order).
 */

typedef short JCOEF;
typedef JCOEF JBLOCK[64];
typedef JBLOCK *JBLOCKROW;
typedef JBLOCKROW *JBLOCKARRAY;
typedef unsigned char **JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE;

typedef struct CompInfo {
    char pad0[0x08];
    int h_samp_factor;         /* 0x08 */
    int v_samp_factor;         /* 0x0c */
    char pad10[0x0c];
    unsigned int width_in_blocks;  /* 0x1c */
    unsigned int height_in_blocks; /* 0x20 */
    char pad24[0x30];
} CompInfo;

typedef struct Coef {
    char pad0[0x08];
    unsigned int iMCU_row_num; /* 0x08 */
    char pad0c[0x34];
    void *whole_image[10];     /* 0x40 */
} Coef;

typedef struct MemMgr {
    char pad0[0x20];
    JBLOCKARRAY (__fastcall *access_virt_barray)(void *cinfo, void *ptr, unsigned int start_row, unsigned int num_rows, int writable);
} MemMgr;

typedef struct FDCT {
    char pad0[0x04];
    void (__fastcall *forward_DCT)(void *cinfo, CompInfo *compptr, JSAMPARRAY sample_data,
        JBLOCKROW coef_blocks, unsigned int start_row, unsigned int start_col, unsigned int num_blocks);
} FDCT;

typedef struct CInfo {
    char pad0[0x04];
    MemMgr *mem;               /* 0x04 */
    char pad08[0x2c];
    int num_components;        /* 0x34 */
    int pad38;
    CompInfo *comp_info;       /* 0x3c */
    char pad40[0xa8];
    int total_iMCU_rows;       /* 0xe8 */
    char padec[0x64];
    Coef *coef;                /* 0x150 */
    char pad154[0x0c];
    FDCT *fdct;                /* 0x160 */
} CInfo;

extern void __fastcall fn_496a20(void *dst, unsigned int size);
extern int __fastcall fn_497230(CInfo *cinfo, JSAMPIMAGE input_buf);

int __fastcall t_497000(CInfo *cinfo, JSAMPIMAGE input_buf)
{
    unsigned int last_iMCU_row;
    CompInfo *compptr;
    Coef *coef;
    int ci;
    int block_row, block_rows;
    int h_samp_factor;
    unsigned int blocks_across, MCU_col_num;
    int ndummy;
    JCOEF last_dc;
    JBLOCKARRAY buffer;
    JBLOCKROW thisrow, lastrow;
    int k;

    coef = cinfo->coef;
    last_iMCU_row = cinfo->total_iMCU_rows - 1;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        buffer = cinfo->mem->access_virt_barray(
            cinfo,
            coef->whole_image[ci],
            coef->iMCU_row_num * compptr->v_samp_factor,
            compptr->v_samp_factor,
            1
        );

        if (coef->iMCU_row_num < last_iMCU_row) {
            block_rows = compptr->v_samp_factor;
        } else {
            block_rows = (int)(compptr->height_in_blocks % (unsigned int)compptr->v_samp_factor);
            if (block_rows == 0) {
                block_rows = compptr->v_samp_factor;
            }
        }

        blocks_across = compptr->width_in_blocks;
        h_samp_factor = compptr->h_samp_factor;
        ndummy = (int)(blocks_across % (unsigned int)h_samp_factor);
        if (ndummy > 0) {
            ndummy = h_samp_factor - ndummy;
        }

        for (block_row = 0; block_row < block_rows; block_row++) {
            thisrow = buffer[block_row];
            cinfo->fdct->forward_DCT(cinfo, compptr, input_buf[ci], thisrow,
                (unsigned int)(block_row * 8), 0, blocks_across);
            if (ndummy > 0) {
                thisrow += blocks_across;
                fn_496a20(thisrow, ndummy * sizeof(JBLOCK));
                last_dc = thisrow[-1][0];
                for (k = 0; k < ndummy; k++) {
                    thisrow[k][0] = last_dc;
                }
            }
        }

        if (coef->iMCU_row_num == last_iMCU_row) {
            unsigned int num_MCUs;
            blocks_across += ndummy;
            num_MCUs = blocks_across / (unsigned int)h_samp_factor;
            for (block_row = block_rows; block_row < compptr->v_samp_factor; block_row++) {
                lastrow = buffer[block_row - 1];
                thisrow = buffer[block_row];
                fn_496a20(thisrow, blocks_across * sizeof(JBLOCK));
                for (MCU_col_num = 0; MCU_col_num < num_MCUs; MCU_col_num++) {
                    last_dc = (lastrow + h_samp_factor)[-1][0];
                    for (k = 0; k < h_samp_factor; k++) {
                        thisrow[k][0] = last_dc;
                    }
                    thisrow += h_samp_factor;
                    lastrow += h_samp_factor;
                }
            }
        }
    }

    return fn_497230(cinfo, input_buf);
}
