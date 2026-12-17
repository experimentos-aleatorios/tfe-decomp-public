/*
 * probes/r_497960/READABLE.c -- Clean C reconstruction of 0x00497960 (306 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497960..0x00497aa0 (TU 101).
 * - Semantics: encode_mcu_huff (IJG libjpeg jchuff). Copies cinfo->dest and
 *   entropy savable state into a 36-byte Snapshot; emits restart marker if due
 *   via fn_497d10; iterates blocks_in_MCU calling fn_497aa0 (encode_one_block)
 *   for each block and updating last_dc_val; commits Snapshot back and updates
 *   restarts_to_go / next_restart_num.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 320/320 B (306 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct HuffTable {
    int codes[256];
    signed char sizes[256];
} HuffTable;

typedef struct CtrlHdr {
    int w0;
    int w1;
} CtrlHdr;

typedef struct CtrlEnt {
    char pad0[0x14];
    int idx2c;       /* +0x14 */
    int idx3c;       /* +0x18 */
} CtrlEnt;

typedef struct BlockData {
    int put_buffer;
    int put_bits;
    int last_dc_val[4]; /* 24 bytes total: 2 bit state + 4 last_dc_val */
} BlockData;

typedef struct CtrlSub {
    char pad0[0x0c];
    BlockData data;  /* +0x0c */
    int field_24;    /* +0x24 */
    int field_28;    /* +0x28 */
    HuffTable *arr2c[4]; /* +0x2c */
    HuffTable *arr3c[4]; /* +0x3c */
} CtrlSub;

typedef struct Ctrl {
    char pad0[0x14];
    CtrlHdr *hdr;        /* +0x14 */
    char pad18[0xa8];
    int field_c0;        /* +0xc0 */
    char padc4[0x2c];
    CtrlEnt *arrF0[6];   /* +0xf0 */
    int count108;        /* +0x108 */
    int ids10c[1];       /* +0x10c */
    char pad110[0x54];
    CtrlSub *sub164;     /* +0x164 */
} Ctrl;

typedef struct Snapshot {
    CtrlHdr hdr;         /* +0x00 */
    BlockData data;      /* +0x08 */
    Ctrl *owner;         /* +0x20 */
} Snapshot;

extern int __fastcall fn_497aa0(Snapshot *s, short *coeff, int base, HuffTable *dcTable, HuffTable *acTable);
extern int __fastcall fn_497d10(Snapshot *s, int val);

int __fastcall t_497960(Ctrl *self, short **arg2)
{
    Snapshot s;
    CtrlSub *sub;
    int i;

    sub = self->sub164;
    s.hdr.w0 = self->hdr->w0;
    s.hdr.w1 = self->hdr->w1;
    s.data = sub->data;
    s.owner = self;

    if (self->field_c0 != 0 && sub->field_24 == 0) {
        if (!fn_497d10(&s, sub->field_28))
            return 0;
    }

    for (i = 0; i < self->count108; i++) {
        int id = self->ids10c[i];
        CtrlEnt *ent = self->arrF0[id];
        if (!fn_497aa0(&s, arg2[i], s.data.last_dc_val[id], sub->arr2c[ent->idx2c], sub->arr3c[ent->idx3c]))
            return 0;
        s.data.last_dc_val[id] = arg2[i][0];
    }

    self->hdr->w0 = s.hdr.w0;
    self->hdr->w1 = s.hdr.w1;
    sub->data = s.data;

    if (self->field_c0 != 0) {
        if (sub->field_24 == 0) {
            sub->field_24 = self->field_c0;
            sub->field_28 = (sub->field_28 + 1) & 7;
        }
        sub->field_24--;
    }

    return 1;
}
