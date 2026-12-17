/*
 * probes/r_4982d0/READABLE.c -- Clean C reconstruction of 0x004982d0 (312 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004982d0..0x00498410 (TU 101, GAME).
 * - Semantics: encode_mcu_DC_first (IJG libjpeg jcphuff). Syncs output
 *   cursor/count from cinfo->dest (+0x14) into entropy (+0x164), emits
 *   restart marker if due via fn_498560, encodes DC differences shifted by
 *   Al (+0x140) using fn_498520 (emit_symbol) and fn_498410 (emit_bits),
 *   writes cursor/count back, and updates restart countdown (+0x44/+0x48).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 320/320 B (312 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Dest4982d0 {
    int next_output_byte;
    int free_in_buffer;
} Dest4982d0;

typedef struct Comp4982d0 {
    char pad0[0x14];
    int dc_tbl_no;         /* +0x14 */
} Comp4982d0;

typedef struct State4982d0 {
    char pad0[0x10];
    int field_10;          /* +0x10 */
    int field_14;          /* +0x14 */
    char pad18[0x0C];
    int last_dc_val[4];    /* +0x24 */
    char pad34[0x10];
    int field_44;          /* +0x44 */
    int field_48;          /* +0x48 */
} State4982d0;

typedef struct Obj4982d0 {
    char pad0[0x14];
    Dest4982d0 *dest;      /* +0x14 */
    char pad18[0xA8];
    int restart_interval;  /* +0xC0 */
    char padC4[0x2C];
    Comp4982d0 *cur_comp[6]; /* +0xF0 */
    int blocks_in_mcu;     /* +0x108 */
    int mcu_membership[10];/* +0x10C */
    char pad134[0x0C];
    int Al;                /* +0x140 */
    char pad144[0x20];
    State4982d0 *entropy;  /* +0x164 */
} Obj4982d0;

extern void __fastcall fn_498560(State4982d0 *state, int arg);
extern void __fastcall fn_498520(State4982d0 *state, int index, int symbol);
extern void __fastcall fn_498410(State4982d0 *state, int val, int bits);

int __fastcall t_4982d0(Obj4982d0 *cinfo, short **MCU_data)
{
    State4982d0 *entropy = cinfo->entropy;
    int Al = cinfo->Al;
    int blkn;

    entropy->field_10 = cinfo->dest->next_output_byte;
    entropy->field_14 = cinfo->dest->free_in_buffer;

    if (cinfo->restart_interval != 0 && entropy->field_44 == 0) {
        fn_498560(entropy, entropy->field_48);
    }

    for (blkn = 0; blkn < cinfo->blocks_in_mcu; blkn++) {
        int ci = cinfo->mcu_membership[blkn];
        Comp4982d0 *compptr = cinfo->cur_comp[ci];
        int temp2 = MCU_data[blkn][0] >> (short)Al;
        int temp;
        int nbits;

        temp = temp2 - entropy->last_dc_val[ci];
        entropy->last_dc_val[ci] = temp2;
        temp2 = temp;
        if (temp < 0) {
            temp = -temp;
            temp2--;
        }

        nbits = 0;
        while (temp != 0) {
            nbits++;
            temp >>= 1;
        }

        fn_498520(entropy, compptr->dc_tbl_no, nbits);
        if (nbits != 0) {
            fn_498410(entropy, temp2, nbits);
        }
    }

    cinfo->dest->next_output_byte = entropy->field_10;
    cinfo->dest->free_in_buffer = entropy->field_14;

    if (cinfo->restart_interval != 0) {
        if (entropy->field_44 == 0) {
            entropy->field_44 = cinfo->restart_interval;
            entropy->field_48 = (entropy->field_48 + 1) & 7;
        }
        entropy->field_44--;
    }

    return 1;
}
