/*
 * probes/r_496be0/READABLE.c -- Clean C reconstruction of 0x00496be0 (178 B code / 192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496be0 (TU 101, GAME).
 * - Semantics: jinit_d_coef_controller(cinfo, need_full_buffer) from IJG libjpeg jdcoefct.c.
 *   Allocates 0x68-byte coef controller via mem->alloc_small, sets start_pass = fn_496ca0,
 *   stores at cinfo+0x150. If need_full_buffer!=0, allocates virtual barray
 *   per component; else allocates 10 MCU_buffer blocks from 0x500 pool.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Vtbl4 {
    void *(__fastcall *alloc_small)(void *cinfo, int pool_id, int size);
    void *(__fastcall *alloc_large)(void *cinfo, int pool_id, int size);
    char pad8[0xc];
    void *(__fastcall *request_virt_barray)(void *cinfo, int pool_id, int pre_zero, int blocksperrow, int numrows, int maxaccess);
} Vtbl4;

typedef struct CompInfo {
    char pad0[0x08];
    int h_samp_factor;     /* +0x08 */
    int v_samp_factor;     /* +0x0c */
    char pad10[0x0c];
    int width_in_blocks;   /* +0x1c */
    int height_in_blocks;  /* +0x20 */
    char pad24[0x30];      /* total stride 0x54 */
} CompInfo;

typedef struct Obj496be0 {
    char pad0[4];
    Vtbl4 *mem;
    char pad8[0x2c];
    int num_components;    /* +0x34 */
    char pad38[4];
    CompInfo *comp_info;   /* +0x3c */
    char pad40[0x110];
    void *coef;            /* +0x150 */
} Obj496be0;

typedef struct Alloc68 {
    void *start_pass;
    char pad4[0x14];
    void *MCU_buffer[10];
    void *whole_image[10];
} Alloc68;

extern int __fastcall fn_4969c0(int a, int b);
extern void __fastcall fn_496ca0(void *cinfo, int pass_mode);

void __fastcall t_496be0(Obj496be0 *cinfo, int need_full_buffer)
{
    Alloc68 *coef;
    int i;

    coef = (Alloc68 *)cinfo->mem->alloc_small(cinfo, 1, 0x68);
    cinfo->coef = coef;
    coef->start_pass = fn_496ca0;

    if (need_full_buffer) {
        CompInfo *compptr = cinfo->comp_info;
        for (i = 0; i < cinfo->num_components; i++, compptr++) {
            coef->whole_image[i] = cinfo->mem->request_virt_barray(
                cinfo, 1, 0,
                fn_4969c0(compptr->width_in_blocks, compptr->h_samp_factor),
                fn_4969c0(compptr->height_in_blocks, compptr->v_samp_factor),
                compptr->v_samp_factor);
        }
    } else {
        char *buffer = (char *)cinfo->mem->alloc_large(cinfo, 1, 0x500);
        for (i = 0; i < 10; i++, buffer += 0x80) {
            coef->MCU_buffer[i] = buffer;
        }
        coef->whole_image[0] = 0;
    }
}
