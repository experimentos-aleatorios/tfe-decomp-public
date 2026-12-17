/*
 * probes/r_497dd0/READABLE.c -- clean C reconstruction of 0x00497dd0.
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497dd0..0x00497e46 (119 B code, 128 B span).
 * - Semantics: dump_buffer / flush_bits wrapper (IJG libjpeg jchuff). Builds
 *   a 36-byte savable_state snapshot holding next_output_byte/free_in_buffer,
 *   bit_buffer/bits_in_buffer (24 bytes), and cinfo; calls fn_497da0(snapshot).
 *   On failure sets msg_code 0x16 on cinfo->err and invokes error_exit(cinfo).
 *   Then writes the snapshot state back to cinfo->dest and entropy.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B (119 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj Obj;

typedef struct VTable {
    void (__fastcall *fn0)(Obj *self);
    unsigned char pad0[0x10];
    int mode;                 /* +0x14 */
} VTable;

typedef struct Pair {
    int first;
    int second;
} Pair;

typedef struct BlockData {
    int v[6];                 /* 24 bytes */
} BlockData;

typedef struct Block {
    unsigned char head[0xc];
    BlockData data;           /* +0xc */
} Block;

struct Obj {
    VTable *vtbl;             /* +0x0 */
    unsigned char pad0[0x10];
    Pair *pair;               /* +0x14 */
    unsigned char pad1[0x14c];
    Block *block;             /* +0x164 */
};

typedef struct Snapshot {
    Pair pair;                /* +0x0 */
    BlockData data;           /* +0x8 */
    Obj *owner;               /* +0x20 */
} Snapshot;

extern int __fastcall fn_497da0(Snapshot *s);

void __fastcall t_497dd0(Obj *self)
{
    Snapshot s;
    Block *block = self->block;

    s.pair.first = self->pair->first;
    s.pair.second = self->pair->second;
    s.data = block->data;
    s.owner = self;

    if (!fn_497da0(&s)) {
        self->vtbl->mode = 0x16;
        self->vtbl->fn0(self);
    }

    self->pair->first = s.pair.first;
    self->pair->second = s.pair.second;
    block->data = s.data;
}
