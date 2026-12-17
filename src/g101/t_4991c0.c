/*
 * probes/r_4991c0/READABLE.c -- Clean C reconstruction of 0x004991c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004991c0..0x0049926f (TU 101, 175 B code / 176 B span, GAME).
 * - Semantics: jinit_d_main_controller-style initialization: errors out with
 *   code 4 if need_full_buffer is nonzero; allocates 0x40-byte MainCtrl at
 *   cinfo+0x14c, sets start_pass=0x00499270; if cinfo->upsample->need_context_rows
 *   (+0x15c+0x08), sets process_data=0x00499470 and calls fn_499640(cinfo);
 *   otherwise sets process_data=0x004992b0 and allocates per-component sarray
 *   buffers via mem->alloc_sarray.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (176/176 B span, 0 differing bytes, 4 relocs),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct MainCtrl MainCtrl;
typedef struct Decompress Decompress;

typedef struct ErrMgr {
    void (__fastcall *error_exit)(Decompress *cinfo);
    int pad04[4];
    int msg_code;
} ErrMgr;

typedef struct MemMgr {
    void *(__fastcall *alloc_small)(Decompress *cinfo, int pool_id, unsigned int sizeofobject);
    void *pad04;
    void *(__fastcall *alloc_sarray)(Decompress *cinfo, int pool_id, unsigned int samplesperrow, unsigned int numrows);
} MemMgr;

typedef struct CompInfo {
    int pad00[2];
    int h_samp_factor;
    int pad0c[4];
    int width_in_blocks;
    int pad20[13];
} CompInfo;

typedef struct Upsample {
    int pad00[2];
    int need_context_rows;
} Upsample;

struct MainCtrl {
    void *start_pass;
    void *process_data;
    void *buffer[14];
};

struct Decompress {
    ErrMgr *err;            /* 0x000 */
    MemMgr *mem;            /* 0x004 */
    int pad08[11];          /* 0x008..0x033 */
    int num_components;     /* 0x034 */
    int pad38;              /* 0x038 */
    CompInfo *comp_info;    /* 0x03c */
    int pad40[40];          /* 0x040..0x0df */
    int field_e0;           /* 0x0e0 */
    int field_e4;           /* 0x0e4 */
    int padE8[25];          /* 0x0e8..0x14b */
    MainCtrl *main;         /* 0x14c */
    int pad150[3];          /* 0x150..0x15b */
    Upsample *upsample;     /* 0x15c */
};

extern void *g_00499270;
extern void *g_00499470;
extern void *g_004992b0;
extern void __fastcall fn_499640(Decompress *cinfo);

void __fastcall t_4991c0(Decompress *cinfo, int need_full_buffer)
{
    MainCtrl *main;
    int ci;
    CompInfo *compptr;

    if (need_full_buffer) {
        cinfo->err->msg_code = 4;
        (*cinfo->err->error_exit)(cinfo);
    }

    main = (MainCtrl *)(*cinfo->mem->alloc_small)(cinfo, 1, sizeof(MainCtrl));
    cinfo->main = main;
    main->start_pass = &g_00499270;

    if (cinfo->upsample->need_context_rows) {
        main->process_data = &g_00499470;
        fn_499640(cinfo);
    } else {
        main->process_data = &g_004992b0;
        for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
            main->buffer[ci] = (*cinfo->mem->alloc_sarray)(
                cinfo, 1,
                (compptr->width_in_blocks * cinfo->field_e0 * 8) / compptr->h_samp_factor,
                cinfo->field_e4);
        }
    }
}
