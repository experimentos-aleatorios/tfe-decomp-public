/*
 * probes/r_496d90/READABLE.c -- Clean C reconstruction of 0x00496d90 (609 B code / 624 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496d90..0x00497000 (TU 101, GAME).
 * - Semantics: compress_data(cinfo, input_buf) from IJG libjpeg jccoefct.c.
 *   Loops over MCU rows and columns, runs forward_DCT per component, zero-pads
 *   and duplicates DC values at image edges via fn_496a20, calls entropy
 *   encode_mcu, and advances iMCU_row_num via fn_496d40 on row completion.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef short JCOEF;
typedef JCOEF JBLOCK[64];
typedef JBLOCK *JBLOCKROW;
typedef unsigned char **JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE;

typedef struct CompInfo {
    int component_id;           /* 0x00 */
    int component_index;        /* 0x04 */
    int h_samp_factor;          /* 0x08 */
    int v_samp_factor;          /* 0x0c */
    int pad10[9];               /* 0x10..0x33 */
    int MCU_width;              /* 0x34 */
    int MCU_height;             /* 0x38 */
    int MCU_blocks;             /* 0x3c */
    int MCU_sample_width;       /* 0x40 */
    int last_col_width;         /* 0x44 */
    int last_row_height;        /* 0x48 */
} CompInfo;

typedef struct Coef {
    void *start_pass;           /* 0x00 */
    void *compress_data;        /* 0x04 */
    unsigned int iMCU_row_num;  /* 0x08 */
    unsigned int MCU_ctr;       /* 0x0c */
    int MCU_vert_offset;        /* 0x10 */
    int MCU_rows_per_iMCU_row;  /* 0x14 */
    JBLOCKROW MCU_buffer[10];   /* 0x18 */
} Coef;

typedef struct FDCT {
    void *start_pass;           /* 0x00 */
    void (__fastcall *forward_DCT)(void *cinfo, CompInfo *compptr, JSAMPARRAY sample_data,
        JBLOCKROW coef_blocks, unsigned int start_row, unsigned int start_col, unsigned int num_blocks); /* 0x04 */
} FDCT;

typedef struct Entropy {
    void *start_pass;           /* 0x00 */
    int (__fastcall *encode_mcu)(void *cinfo, JBLOCKROW *MCU_data); /* 0x04 */
} Entropy;

typedef struct CInfo {
    int pad0[0x3a];             /* 0x00..0xe7 */
    unsigned int total_iMCU_rows; /* 0xe8 */
    int comps_in_scan;          /* 0xec */
    CompInfo *cur_comp_info[4]; /* 0xf0 */
    unsigned int MCUs_per_row;  /* 0x100 */
    int pad104[0x13];           /* 0x104..0x14f */
    Coef *coef;                 /* 0x150 */
    int pad154[3];              /* 0x154..0x15f */
    FDCT *fdct;                 /* 0x160 */
    Entropy *entropy;           /* 0x164 */
} CInfo;

extern void __fastcall fn_496a20(void *dst, unsigned int size);
extern void __fastcall fn_496d40(CInfo *cinfo);

int __fastcall t_496d90(CInfo *cinfo, JSAMPIMAGE input_buf)
{
    Coef *coef = cinfo->coef;
    unsigned int MCU_col_num;
    unsigned int last_MCU_col = cinfo->MCUs_per_row - 1;
    unsigned int last_iMCU_row = cinfo->total_iMCU_rows - 1;
    int blkn, bi, ci, yindex, yoffset, blockcnt;
    unsigned int ypos, xpos;
    CompInfo *compptr;

    for (yoffset = coef->MCU_vert_offset; yoffset < coef->MCU_rows_per_iMCU_row; yoffset++) {
        for (MCU_col_num = coef->MCU_ctr; MCU_col_num <= last_MCU_col; MCU_col_num++) {
            blkn = 0;
            for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
                compptr = cinfo->cur_comp_info[ci];
                blockcnt = (MCU_col_num < last_MCU_col) ? compptr->MCU_width : compptr->last_col_width;
                xpos = MCU_col_num * compptr->MCU_sample_width;
                ypos = yoffset * 8;
                for (yindex = 0; yindex < compptr->MCU_height; yindex++) {
                    if (coef->iMCU_row_num < last_iMCU_row || yoffset + yindex < compptr->last_row_height) {
                        cinfo->fdct->forward_DCT(cinfo, compptr, input_buf[ci], coef->MCU_buffer[blkn], ypos, xpos, blockcnt);
                        if (blockcnt < compptr->MCU_width) {
                            fn_496a20(coef->MCU_buffer[blkn + blockcnt], (compptr->MCU_width - blockcnt) * sizeof(JBLOCK));
                            for (bi = blockcnt; bi < compptr->MCU_width; bi++) {
                                coef->MCU_buffer[blkn + bi][0][0] = coef->MCU_buffer[blkn + bi - 1][0][0];
                            }
                        }
                    } else {
                        fn_496a20(coef->MCU_buffer[blkn], compptr->MCU_width * sizeof(JBLOCK));
                        for (bi = 0; bi < compptr->MCU_width; bi++) {
                            coef->MCU_buffer[blkn + bi][0][0] = coef->MCU_buffer[blkn - 1][0][0];
                        }
                    }
                    blkn += compptr->MCU_width;
                    ypos += 8;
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
