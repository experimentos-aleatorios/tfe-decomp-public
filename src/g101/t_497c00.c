/*
 * probes/r_497c00/cand.c -- Clean C reconstruction of 0x00497c00
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497c00..0x00497ce0 (TU 101, GAME), 218 B of code.
 * - Semantics: Bit-stream writer. Packs the low `bits` bits of `value` into
 *   the writer's 24-bit bit buffer; whenever at least 8 bits are pending the
 *   top byte is emitted to the output buffer. A 0xFF byte is byte-stuffed
 *   with a following 0x00. When the output buffer runs dry, fn_497ce0
 *   flushes it; a failed flush aborts with 0. A `bits` count of zero is an
 *   error: code 0x27 is raised in the attached state object and the owner's
 *   report handler is invoked.
 * - Inputs: ecx = this (BitWriter*), edx = value, stack arg = bits.
 *   Returns 1 on success, 0 when a flush fails.
 * - Globals/structs: none global; layout is documented per field offset.
 *   The writer owns an "owner" object (writer +0x20) that points at the
 *   shared state object; the state holds the report handler (+0x00) and the
 *   error code (+0x14).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct BitWriterOwner BitWriterOwner;

typedef struct BitWriterState {
    void (__fastcall *report)(BitWriterOwner *owner); /* +0x00 */
    int pad4[4];                                     /* +0x04 */
    int errorCode;                                   /* +0x14 */
} BitWriterState;

struct BitWriterOwner {
    BitWriterState *state; /* +0x00 */
};

typedef struct BitWriter {
    unsigned char *ptr;        /* +0x00 next output byte */
    int remaining;             /* +0x04 bytes left in the output buffer */
    unsigned int bitBuf;       /* +0x08 pending bits, MSB first */
    int bitCount;              /* +0x0C number of pending bits */
    unsigned char pad10[0x10]; /* +0x10 */
    BitWriterOwner *owner;     /* +0x20 */
} BitWriter;

extern int __fastcall fn_497ce0(BitWriter *bw);

int __fastcall t_497c00(BitWriter *bw, unsigned int value, int bits)
{
    int bitCount;
    unsigned int bitBuf;

    bitCount = bw->bitCount;

    if (bits == 0) {
        bw->owner->state->errorCode = 0x27;
        bw->owner->state->report(bw->owner);
    }

    {
        unsigned int mask;

        bitCount += bits;
        mask = (1u << bits) - 1u;
        bitBuf = bw->bitBuf | ((value & mask) << (24 - bitCount));
    }

    if (bitCount >= 8) {
        /* The guard above and the loop test below are the same condition;
         * the original keeps both, which is what fixes the block layout. */
        while (bitCount >= 8) {
            unsigned int byte;

            byte = (bitBuf >> 16) & 0xFFu;
            *bw->ptr = (unsigned char)byte;
            bw->ptr++;
            bw->remaining--;
            if (bw->remaining == 0) {
                if (!fn_497ce0(bw))
                    return 0;
            }

            if (byte == 0xFFu) { /* stuff a zero after an 0xFF byte */
                *bw->ptr = 0;
                bw->ptr++;
                bw->remaining--;
                if (bw->remaining == 0) {
                    if (!fn_497ce0(bw))
                        return 0;
                }
            }

            bitCount -= 8;
            bitBuf <<= 8;
        }
        bw->bitBuf = bitBuf;
        bw->bitCount = bitCount;
        return 1;
    }

    bw->bitBuf = bitBuf;
    bw->bitCount = bitCount;
    return 1;
}
