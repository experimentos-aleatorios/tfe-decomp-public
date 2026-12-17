/*
 * probes/r_496d40/READABLE.c -- Clean C reconstruction of 0x00496d40 (74 B + 6 B align = 80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496d40..0x00496d90 (TU 101, GAME).
 * - Semantics: start_iMCU_row (IJG libjpeg jccoefct.c) — updates MCU_rows_per_iMCU_row (0x14),
 *   MCU_ctr (0x0c), and MCU_vert_offset (0x10) on coef controller at +0x150.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Sub150 {
    unsigned char pad0[0x08];
    unsigned int iMCU_row_num;
    unsigned int MCU_ctr;
    unsigned int MCU_vert_offset;
    unsigned int MCU_rows_per_iMCU_row;
} Sub150;

typedef struct SubF0 {
    unsigned char pad0[0x0c];
    unsigned int v_samp_factor;
    unsigned char pad10[0x38];
    unsigned int last_row_height;
} SubF0;

typedef struct Obj496D40 {
    unsigned char pad0[0xe8];
    unsigned int total_iMCU_rows;
    int comps_in_scan;
    SubF0 *cur_comp_info[4];
    unsigned char pad100[0x50];
    Sub150 *coef;
} Obj496D40;

void __fastcall t_496d40(Obj496D40 *cinfo)
{
    Sub150 *coef = cinfo->coef;

    if (cinfo->comps_in_scan > 1) {
        coef->MCU_rows_per_iMCU_row = 1;
    } else {
        if (coef->iMCU_row_num < (cinfo->total_iMCU_rows - 1))
            coef->MCU_rows_per_iMCU_row = cinfo->cur_comp_info[0]->v_samp_factor;
        else
            coef->MCU_rows_per_iMCU_row = cinfo->cur_comp_info[0]->last_row_height;
    }

    coef->MCU_ctr = 0;
    coef->MCU_vert_offset = 0;
}
