/*
 * probes/r_497fc0/READABLE.c -- Clean C reconstruction of 0x00497fc0 (252 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497fc0..0x004980c0 (TU 101, GAME).
 * - Semantics: finish_pass_gather (IJG libjpeg jchuff). Iterates
 *   comps_in_scan (+0xEC) components in cur_comp_info (+0xF0). Tracks two
 *   4-slot did_dc/did_ac flag arrays. For each unseen dc_tbl_no (+0x14) and
 *   ac_tbl_no (+0x18), lazily allocates dc/ac_huff_ptrs[tbl] (+0x50/+0x60)
 *   via fn_493930 (jpeg_alloc_huff_table), then calls fn_497540 (jpeg_gen_optimal_table)
 *   with entropy->dc/ac_count_ptrs[tbl] (+0x4C/+0x5C).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 256/256 B (252 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct CompInfo {
    char pad00[0x14];
    int dc_tbl_no;         /* +0x14 */
    int ac_tbl_no;         /* +0x18 */
} CompInfo;

typedef struct Ctx497fc0 {
    char pad00[0x4C];
    void *field4C[4];      /* +0x4C */
    void *field5C[4];      /* +0x5C */
} Ctx497fc0;

typedef struct Obj497fc0 {
    char pad00[0x50];
    void *field50[4];      /* +0x50 */
    void *field60[4];      /* +0x60 */
    char pad70[0xEC - 0x70];
    int ec_count;          /* +0xEC */
    CompInfo *entries[6];  /* +0xF0 */
    char pad108[0x164 - 0x108];
    Ctx497fc0 *ctx;        /* +0x164 */
} Obj497fc0;

extern void *__fastcall fn_493930(Obj497fc0 *self);
extern void __fastcall fn_497540(Obj497fc0 *self, void *a, void *b);

void __fastcall t_497fc0(Obj497fc0 *self)
{
    int doneA[4];
    int doneB[4];
    Ctx497fc0 *ctx;
    int i;

    ctx = self->ctx;
    for (i = 0; i < 4; i++) {
        doneB[i] = 0;
        doneA[i] = 0;
    }

    for (i = 0; i < self->ec_count; i++) {
        CompInfo *comp = self->entries[i];
        int idxA = comp->dc_tbl_no;
        int idxB = comp->ac_tbl_no;

        if (!doneA[idxA]) {
            if (self->field50[idxA] == 0) {
                self->field50[idxA] = fn_493930(self);
            }
            fn_497540(self, self->field50[idxA], ctx->field4C[idxA]);
            doneA[idxA] = 1;
        }

        if (!doneB[idxB]) {
            if (self->field60[idxB] == 0) {
                self->field60[idxB] = fn_493930(self);
            }
            fn_497540(self, self->field60[idxB], ctx->field5C[idxB]);
            doneB[idxB] = 1;
        }
    }
}
