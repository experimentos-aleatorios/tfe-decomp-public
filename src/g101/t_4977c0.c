/*
 * probes/r_4977c0/READABLE.c -- Clean C reconstruction of 0x004977c0 (401 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004977c0..0x00497960 (TU 101, GAME).
 * - Semantics: start_pass_huff (IJG libjpeg jchuff). Sets encode_mcu and
 *   finish_pass pointers on entropy (+0x04/+0x08) depending on gather_statistics.
 *   Validates dc_tbl_no and ac_tbl_no for each component in scan; in gather mode
 *   allocates/zeroes 0x404-byte count tables, otherwise derives Huffman tables
 *   via fn_497420. Resets last_dc_val, bit state, and restart counters.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 416/416 B (401 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

#include <string.h>
#pragma intrinsic(memset)

typedef struct Ctx Ctx;

typedef struct ErrMgr {
    void (__fastcall *error_exit)(Ctx *cinfo); /* +0x00 */
    unsigned char pad04[0x10];
    int msg_code;                              /* +0x14 */
    int msg_parm[1];                           /* +0x18 */
} ErrMgr;

typedef struct MemMgr {
    void *(__fastcall *alloc_small)(Ctx *cinfo, int pool_id, unsigned int size); /* +0x00 */
} MemMgr;

typedef struct CompInfo {
    unsigned char pad00[0x14];
    int dc_tbl_no;                             /* +0x14 */
    int ac_tbl_no;                             /* +0x18 */
} CompInfo;

typedef struct Entropy {
    unsigned char pad00[0x04];
    void *encode_mcu;                          /* +0x04 */
    void *finish_pass;                         /* +0x08 */
    int put_buffer;                            /* +0x0c */
    int put_bits;                              /* +0x10 */
    int last_dc_val[4];                        /* +0x14 */
    int restarts_to_go;                        /* +0x24 */
    int next_restart_num;                      /* +0x28 */
    void *dc_derived_tbls[4];                  /* +0x2c */
    void *ac_derived_tbls[4];                  /* +0x3c */
    void *dc_count_ptrs[4];                    /* +0x4c */
    void *ac_count_ptrs[4];                    /* +0x5c */
} Entropy;

struct Ctx {
    ErrMgr *err;                               /* +0x00 */
    MemMgr *mem;                               /* +0x04 */
    unsigned char pad08[0x48];
    void *dc_huff_tbl_ptrs[4];                 /* +0x50 */
    void *ac_huff_tbl_ptrs[4];                 /* +0x60 */
    unsigned char pad70[0x50];
    int restart_interval;                      /* +0xc0 */
    unsigned char padc4[0x28];
    int comps_in_scan;                         /* +0xec */
    CompInfo *cur_comp_info[6];                /* +0xf0 */
    unsigned char pad108[0x5c];
    Entropy *entropy;                          /* +0x164 */
};

extern void __fastcall fn_497420(Ctx *cinfo, void *htbl, void **pdtbl);
extern void __fastcall fn_497e50(void);
extern void __fastcall fn_497fc0(void);
extern void __fastcall fn_497960(void);
extern void __fastcall fn_497dd0(void);

void __fastcall t_4977c0(Ctx *cinfo, int gather_statistics)
{
    Entropy *entropy = cinfo->entropy;
    int ci;

    if (gather_statistics) {
        entropy->encode_mcu = (void *)fn_497e50;
        entropy->finish_pass = (void *)fn_497fc0;
    } else {
        entropy->encode_mcu = (void *)fn_497960;
        entropy->finish_pass = (void *)fn_497dd0;
    }

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        CompInfo *compptr = cinfo->cur_comp_info[ci];
        int dctbl = compptr->dc_tbl_no;
        int actbl = compptr->ac_tbl_no;

        if (dctbl < 0 || dctbl >= 4 || (cinfo->dc_huff_tbl_ptrs[dctbl] == 0 && !gather_statistics)) {
            cinfo->err->msg_code = 0x31;
            cinfo->err->msg_parm[0] = dctbl;
            (*cinfo->err->error_exit)(cinfo);
        }

        if (actbl < 0 || actbl >= 4 || (cinfo->ac_huff_tbl_ptrs[actbl] == 0 && !gather_statistics)) {
            cinfo->err->msg_code = 0x31;
            cinfo->err->msg_parm[0] = actbl;
            (*cinfo->err->error_exit)(cinfo);
        }

        if (gather_statistics) {
            if (entropy->dc_count_ptrs[dctbl] == 0)
                entropy->dc_count_ptrs[dctbl] = (*cinfo->mem->alloc_small)(cinfo, 1, 0x404);
            memset(entropy->dc_count_ptrs[dctbl], 0, 0x404);
            if (entropy->ac_count_ptrs[actbl] == 0)
                entropy->ac_count_ptrs[actbl] = (*cinfo->mem->alloc_small)(cinfo, 1, 0x404);
            memset(entropy->ac_count_ptrs[actbl], 0, 0x404);
        } else {
            fn_497420(cinfo, cinfo->dc_huff_tbl_ptrs[dctbl], &entropy->dc_derived_tbls[dctbl]);
            fn_497420(cinfo, cinfo->ac_huff_tbl_ptrs[actbl], &entropy->ac_derived_tbls[actbl]);
        }

        entropy->last_dc_val[ci] = 0;
    }

    entropy->put_buffer = 0;
    entropy->put_bits = 0;
    entropy->restarts_to_go = cinfo->restart_interval;
    entropy->next_restart_num = 0;
}
