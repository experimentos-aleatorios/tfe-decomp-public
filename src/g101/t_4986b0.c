/*
 * probes/r_4986b0/READABLE.c -- clean C reconstruction of PC.EXE 0x004986b0
 *
 * PORT NOTES:
 * - Target: 0x004986b0..0x004987f6 in GAME/TU 101 (389 B code, 400 B span).
 *   No direct callers; reached indirectly through the encoder dispatch table.
 * - Signature: int __fastcall t_4986b0(Encoder *enc, short **src).
 *
 * Semantics:
 *   Encodes one block of quantised coefficients into the block's bit stream.
 *   1. Seed the bit stream cursor/count from the caller's buffer descriptor
 *      (enc->buf->ptr / enc->buf->count -> BitStream +0x10 / +0x14).
 *   2. If the encoder wants a frame tagged (enc->frames != 0) and no frame is
 *      currently open, open one with the rotating slot index (fn_498560).
 *   3. For i in [enc->first, enc->last]: fetch the coefficient through the
 *      permutation table g_004aad98[i]; zero coefficients extend the current
 *      run of zeros.  Otherwise right-shift the magnitude by enc->shift
 *      (negatives keep the sign flag via a ~ of the shifted magnitude),
 *      flush any pending padding bits (fn_498620), emit one 0xf0 pack per 16
 *      units of zero-run, then emit the combined ((run << 4) | bitcount) code
 *      (fn_498520) followed by the value itself (fn_498410).
 *   4. Leftover zeros bump the pending-padding counter; hitting 0x7fff forces
 *      a flush so the counter never saturates.
 *   5. Write the bit stream cursor/count back to the caller's descriptor and,
 *      when a frame is outstanding, arm/count down the frame slot.
 *   Always returns 1.
 *
 * Globals / structs:
 *   g_004aad98  int[64] coefficient permutation table.
 *   Encoder     0x14 Buffer*, 0xc0 frames-requested, 0x134 first, 0x138 last,
 *               0x140 shift, 0x164 BitStream*.
 *   BitStream   0x0c acc, 0x10 ptr, 0x14 count, 0x34 table, 0x38 pending,
 *               0x44 frames, 0x48 slot.
 *
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * Verification: 400/400 B, 0 differing bytes, 7 relocs, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 *
 * Idioms that were required to match the original codegen:
 * - `short **src` with a deferred `samples = *src;` places the load of the
 *   third (stack) argument after the ebx/ebp/esi/edi prologue, as in target.
 * - The bit-count loop is written `while ((rest >>= 1) != 0) nbits++;` so the
 *   condition folds into the SAR's ZF, producing the 1 / inc / sar / jne shape.
 * - The zero-run packer is a `do { ... } while (--blocks != 0);` loop with an
 *   unsigned `nz >> 4` count, matching the shr/dec/jne sequence.
 */

typedef struct BitStream {
    char pad00[0x0c];
    int acc;                  /* 0x0c  bit accumulator / partial word   */
    unsigned char *ptr;       /* 0x10  output cursor                    */
    int count;                /* 0x14  saved caller buffer word count   */
    char pad18[8];            /* 0x18                                   */
    void *inner;              /* 0x20                                  */
    int field_24;             /* 0x24                                   */
    int field_28;             /* 0x28                                   */
    int field_2c;             /* 0x2c                                   */
    int field_30;             /* 0x30                                   */
    int table;                /* 0x34  current table selector           */
    unsigned int pending;     /* 0x38  pending padding bits counter     */
    int field_3c;             /* 0x3c                                   */
    int field_40;             /* 0x40                                   */
    int frames;               /* 0x44  queued frame slots               */
    int slot;                 /* 0x48  rotating frame slot index        */
} BitStream;

typedef struct Buffer {
    unsigned char *ptr;       /* destination cursor (word aligned)      */
    int count;                /* destination word count                 */
} Buffer;

extern int g_004aad98[64];

extern void __fastcall fn_498520(BitStream *bs, int index, int subindex);
extern void __fastcall fn_498560(BitStream *bs, int slot);
extern void __fastcall fn_498620(BitStream *bs);
extern void __fastcall fn_498410(BitStream *bs, int value, int nbits);

typedef struct Encoder {
    char pad00[0x14];
    Buffer *buf;              /* 0x14 source/destination buffer state   */
    char pad18[0xc0 - 0x18];
    int frames;               /* 0xc0 number of frames to tag           */
    char padc4[0x134 - 0xc4];
    int first;                /* 0x134 index of first coefficient       */
    int last;                 /* 0x138 index of last coefficient        */
    char pad13c[0x140 - 0x13c];
    int shift;                /* 0x140 right shift of the magnitude     */
    char pad144[0x164 - 0x144];
    BitStream *bs;            /* 0x164 bit stream state                 */
} Encoder;

int __fastcall t_4986b0(Encoder *enc, short **src)
{
    BitStream *bs = enc->bs;
    int shift = enc->shift;
    int last = enc->last;
    short *samples;
    int nz;
    int i;

    bs->ptr = enc->buf->ptr;
    bs->count = enc->buf->count;

    if (enc->frames != 0 && bs->frames == 0)
        fn_498560(bs, bs->slot);

    samples = *src;
    nz = 0;

    for (i = enc->first; i <= last; i++) {
        int v = samples[g_004aad98[i]];
        int value;
        int nbits;
        int rest;

        if (v == 0) {
            nz++;
            continue;
        }
        if (v < 0) {
            v = -v;
            v >>= shift;
            value = ~v;
        } else {
            v >>= shift;
            value = v;
        }
        if (v == 0) {
            nz++;
            continue;
        }

        if (bs->pending > 0)
            fn_498620(bs);

        if (nz > 0xf) {
            unsigned int blocks = (unsigned int)nz >> 4;

            do {
                fn_498520(bs, bs->table, 0xf0);
                nz -= 0x10;
            } while (--blocks != 0);
        }

        nbits = 1;
        rest = v;
        while ((rest >>= 1) != 0)
            nbits++;

        fn_498520(bs, bs->table, (nz << 4) + nbits);
        fn_498410(bs, value, nbits);
        nz = 0;
    }

    if (nz > 0) {
        if (++bs->pending == 0x7fff)
            fn_498620(bs);
    }

    enc->buf->ptr = bs->ptr;
    enc->buf->count = bs->count;

    if (enc->frames != 0) {
        if (bs->frames == 0) {
            bs->frames = enc->frames;
            bs->slot = (bs->slot + 1) & 7;
        }
        bs->frames--;
    }

    return 1;
}
