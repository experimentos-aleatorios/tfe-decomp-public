/*
 * probes/r_4980c0/READABLE.c -- Clean C reconstruction of 0x004980c0 (53 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004980c0..0x004980f5 (TU 101, GAME).
 * - Semantics: jinit_phuff_encoder (IJG libjpeg). Allocates 0x6c-byte phuff_entropy_encoder
 *   via cinfo->mem->alloc_small(cinfo, JPOOL_IMAGE, 0x6c), stores at cinfo+0x164,
 *   sets pub.start_pass = fn_498100, clears derived_tbls/bit_count_tbls (4 pairs at
 *   +0x4C/+0x5C), and clears bit_buffer/count (+0x40).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B (53 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj6C {
    void (__fastcall *start_pass)(void *cinfo, int gather); /* +0x00 */
    unsigned char pad04[0x3C];
    int field_40;           /* +0x40 */
    unsigned char pad44[0x08];
    int *arr4C[4];          /* +0x4C */
    int *arr5C[4];          /* +0x5C */
} Obj6C;

typedef struct MemMgr {
    Obj6C *(__fastcall *alloc_small)(void *cinfo, int pool_id, unsigned int sizeofobject); /* +0x00 */
} MemMgr;

typedef struct This4980C0 {
    unsigned char pad00[0x04];
    MemMgr *mem;            /* +0x04 */
    unsigned char pad08[0x15C];
    Obj6C *entropy;         /* +0x164 */
} This4980C0;

extern void __fastcall fn_498100(void *cinfo, int gather);

void __fastcall t_4980c0(This4980C0 *cinfo)
{
    Obj6C *entropy;
    int i;

    entropy = (*cinfo->mem->alloc_small)(cinfo, 1, sizeof(Obj6C));
    cinfo->entropy = entropy;
    entropy->start_pass = fn_498100;

    for (i = 0; i < 4; i++) {
        entropy->arr4C[i] = 0;
        entropy->arr5C[i] = 0;
    }
    entropy->field_40 = 0;
}
