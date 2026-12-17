/*
 * probes/r_498100/READABLE.c -- Clean C reconstruction of 0x00498100 (450 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498100..0x004982c2 (TU 101, GAME).
 * - Semantics: start_pass_phuff (IJG libjpeg jcphuff). Selects encode_mcu
 *   (fn_4982d0, fn_4986b0, fn_498840, or fn_498900) and finish_pass (fn_498b40
 *   or fn_498b00) based on is_DC_band (Ss == 0) and Ah == 0. Allocates 1000-byte
 *   bit_buffer (+0x40) on AC refine pass if NULL. Validates Huffman tables for
 *   scan components; allocates/zeroes 0x404-byte count tables in gather mode,
 *   else derives Huffman tables via fn_497420. Resets EOBRUN/BE/bit state/restart.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 464/464 B (450 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

#include <string.h>
#pragma intrinsic(memset)

typedef struct CInfo CInfo;

typedef struct ErrMgr {
    void (__fastcall *error_exit)(CInfo *cinfo); /* +0x00 */
    char pad04[0x10];
    int msg_code;                              /* +0x14 */
    int msg_parm[1];                           /* +0x18 */
} ErrMgr;

typedef struct MemMgr {
    void *(__fastcall *alloc_small)(CInfo *cinfo, int pool_id, unsigned int size); /* +0x00 */
} MemMgr;

typedef struct CompInfo {
    char pad00[0x14];
    int dc_tbl_no;                             /* +0x14 */
    int ac_tbl_no;                             /* +0x18 */
} CompInfo;

typedef struct Entropy {
    char pad00[0x04];
    void *encode_mcu;                          /* +0x04 */
    void *finish_pass;                         /* +0x08 */
    int gather_statistics;                     /* +0x0c */
    char pad10[0x08];
    int put_buffer;                            /* +0x18 */
    int put_bits;                              /* +0x1c */
    CInfo *cinfo;                              /* +0x20 */
    int last_dc_val[4];                        /* +0x24 */
    int ac_tbl_no;                             /* +0x34 */
    int eobrun;                                /* +0x38 */
    int be;                                    /* +0x3c */
    void *bit_buffer;                          /* +0x40 */
    int restarts_to_go;                        /* +0x44 */
    int next_restart_num;                      /* +0x48 */
    void *derived_tbls[4];                     /* +0x4c */
    void *count_ptrs[4];                       /* +0x5c */
} Entropy;

struct CInfo {
    ErrMgr *err;                               /* +0x00 */
    MemMgr *mem;                               /* +0x04 */
    char pad08[0x48];
    void *dc_huff_tbl_ptrs[4];                 /* +0x50 */
    void *ac_huff_tbl_ptrs[4];                 /* +0x60 */
    char pad70[0x50];
    int restart_interval;                      /* +0xc0 */
    char padc4[0x28];
    int comps_in_scan;                         /* +0xec */
    CompInfo *cur_comp_info[6];                /* +0xf0 */
    char pad108[0x2c];
    int Ss;                                    /* +0x134 */
    int Se;                                    /* +0x138 */
    int Ah;                                    /* +0x13c */
    int Al;                                    /* +0x140 */
    char pad144[0x20];
    Entropy *entropy;                          /* +0x164 */
};

extern void __fastcall fn_497420(CInfo *cinfo, void *htbl, void **pdtbl);
extern void __fastcall fn_4982d0(void);
extern void __fastcall fn_4986b0(void);
extern void __fastcall fn_498840(void);
extern void __fastcall fn_498900(void);
extern void __fastcall fn_498b40(void);
extern void __fastcall fn_498b00(void);

void __fastcall t_498100(CInfo *cinfo, int gather_statistics)
{
    Entropy *entropy = cinfo->entropy;
    int is_DC_band;
    int ci;
    int tbl;

    entropy->cinfo = cinfo;
    entropy->gather_statistics = gather_statistics;

    is_DC_band = (cinfo->Ss == 0);
    if (cinfo->Ah == 0) {
        if (is_DC_band) {
            entropy->encode_mcu = (void *)fn_4982d0;
        } else {
            entropy->encode_mcu = (void *)fn_4986b0;
        }
    } else {
        if (is_DC_band) {
            entropy->encode_mcu = (void *)fn_498840;
        } else {
            entropy->encode_mcu = (void *)fn_498900;
            if (entropy->bit_buffer == 0) {
                entropy->bit_buffer = (*cinfo->mem->alloc_small)(cinfo, 1, 1000);
            }
        }
    }

    if (gather_statistics) {
        entropy->finish_pass = (void *)fn_498b40;
    } else {
        entropy->finish_pass = (void *)fn_498b00;
    }

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        CompInfo *compptr = cinfo->cur_comp_info[ci];
        entropy->last_dc_val[ci] = 0;

        if (is_DC_band) {
            if (cinfo->Ah != 0)
                continue;
            tbl = compptr->dc_tbl_no;
            if (tbl < 0 || tbl >= 4 || (cinfo->dc_huff_tbl_ptrs[tbl] == 0 && !gather_statistics)) {
                cinfo->err->msg_code = 0x31;
                cinfo->err->msg_parm[0] = tbl;
                (*cinfo->err->error_exit)(cinfo);
            }
        } else {
            tbl = compptr->ac_tbl_no;
            entropy->ac_tbl_no = tbl;
            if (tbl < 0 || tbl >= 4 || (cinfo->ac_huff_tbl_ptrs[tbl] == 0 && !gather_statistics)) {
                cinfo->err->msg_code = 0x31;
                cinfo->err->msg_parm[0] = tbl;
                (*cinfo->err->error_exit)(cinfo);
            }
        }

        if (gather_statistics) {
            if (entropy->count_ptrs[tbl] == 0) {
                entropy->count_ptrs[tbl] = (*cinfo->mem->alloc_small)(cinfo, 1, 0x404);
            }
            memset(entropy->count_ptrs[tbl], 0, 0x404);
        } else {
            if (is_DC_band) {
                fn_497420(cinfo, cinfo->dc_huff_tbl_ptrs[tbl], &entropy->derived_tbls[tbl]);
            } else {
                fn_497420(cinfo, cinfo->ac_huff_tbl_ptrs[tbl], &entropy->derived_tbls[tbl]);
            }
        }
    }

    entropy->eobrun = 0;
    entropy->be = 0;
    entropy->put_buffer = 0;
    entropy->put_bits = 0;
    entropy->restarts_to_go = cinfo->restart_interval;
    entropy->next_restart_num = 0;
}
