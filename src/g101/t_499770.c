/*
 * probes/r_499770/READABLE.c -- Clean C reconstruction of 0x00499770
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499770..0x004998e6 (TU 101, 374 B code / 384 B span, GAME).
 * - Semantics: jinit_upsampler-style initialization: allocates 0x34-byte Upsample
 *   struct at cinfo+0x15c, sets start_pass=0x0046d2b0, upsample=0x004998f0,
 *   need_context_rows=0; errors out with 0x17 if ccir601_sampling is set;
 *   selects per-component upsample methods (0x49a000, 0x499b20, 0x499b70,
 *   0x499d00, 0x499c20, 0x499980) or errors with 0x25; emits warning 0x62 if
 *   do_fancy_upsampling is set but a non-fancy path was chosen.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (384/384 B span, 0 differing bytes, 8 relocs),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct CompInfo {
    int pad00[2];           /* 0x00..0x07 */
    int h_samp_factor;      /* 0x08 */
    int v_samp_factor;      /* 0x0c */
    int pad10[17];          /* 0x10..0x53 */
} CompInfo;

typedef struct Upsample {
    void *start_pass;       /* 0x00 */
    void *upsample;         /* 0x04 */
    int need_context_rows;  /* 0x08 */
    void *methods[10];      /* 0x0c..0x33 */
} Upsample;

typedef struct Decompress Decompress;

typedef struct ErrMgr {
    void (__fastcall *error_exit)(Decompress *cinfo);
    void (__fastcall *emit_message)(Decompress *cinfo, int msg_level);
    int pad08[3];
    int msg_code;
} ErrMgr;

typedef struct MemMgr {
    void *(__fastcall *alloc_small)(Decompress *cinfo, int pool_id, unsigned int sizeofobject);
} MemMgr;

struct Decompress {
    ErrMgr *err;            /* 0x000 */
    MemMgr *mem;            /* 0x004 */
    int pad08[11];          /* 0x008..0x033 */
    int num_components;     /* 0x034 */
    int pad38;              /* 0x038 */
    CompInfo *comp_info;    /* 0x03c */
    int pad40[29];          /* 0x040..0x0b3 */
    int ccir601_sampling;   /* 0x0b4 */
    int do_fancy_upsampling;/* 0x0b8 */
    int padbc[9];           /* 0x0bc..0x0df */
    int max_h_samp_factor;  /* 0x0e0 */
    int max_v_samp_factor;  /* 0x0e4 */
    int padE8[29];          /* 0x0e8..0x15b */
    Upsample *upsample;     /* 0x15c */
};

extern void *g_0046d2b0;
extern void *g_004998f0;
extern void *g_0049a000;
extern void *g_00499b20;
extern void *g_00499b70;
extern void *g_00499d00;
extern void *g_00499c20;
extern void *g_00499980;

void __fastcall t_499770(Decompress *cinfo)
{
    Upsample *upsample;
    int ci;
    CompInfo *compptr;
    int want_fancy = 1;

    upsample = (Upsample *)(*cinfo->mem->alloc_small)(cinfo, 1, sizeof(Upsample));
    cinfo->upsample = upsample;
    upsample->start_pass = &g_0046d2b0;
    upsample->upsample = &g_004998f0;
    upsample->need_context_rows = 0;

    if (cinfo->ccir601_sampling) {
        cinfo->err->msg_code = 0x17;
        (*cinfo->err->error_exit)(cinfo);
    }

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        if (compptr->h_samp_factor == cinfo->max_h_samp_factor &&
            compptr->v_samp_factor == cinfo->max_v_samp_factor) {
            if (cinfo->do_fancy_upsampling) {
                upsample->methods[ci] = &g_0049a000;
                upsample->need_context_rows = 1;
            } else {
                upsample->methods[ci] = &g_00499b20;
            }
        } else if (compptr->h_samp_factor * 2 == cinfo->max_h_samp_factor &&
                   compptr->v_samp_factor == cinfo->max_v_samp_factor) {
            want_fancy = 0;
            upsample->methods[ci] = &g_00499b70;
        } else if (compptr->h_samp_factor * 2 == cinfo->max_h_samp_factor &&
                   compptr->v_samp_factor * 2 == cinfo->max_v_samp_factor) {
            if (cinfo->do_fancy_upsampling) {
                upsample->methods[ci] = &g_00499d00;
                upsample->need_context_rows = 1;
            } else {
                upsample->methods[ci] = &g_00499c20;
            }
        } else if ((cinfo->max_h_samp_factor % compptr->h_samp_factor) == 0 &&
                   (cinfo->max_v_samp_factor % compptr->v_samp_factor) == 0) {
            want_fancy = 0;
            upsample->methods[ci] = &g_00499980;
        } else {
            cinfo->err->msg_code = 0x25;
            (*cinfo->err->error_exit)(cinfo);
        }
    }

    if (cinfo->do_fancy_upsampling && !want_fancy) {
        cinfo->err->msg_code = 0x62;
        (*cinfo->err->emit_message)(cinfo, 0);
    }
}
