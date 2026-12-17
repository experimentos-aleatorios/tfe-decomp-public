/*
 * probes/r_498410/READABLE.c -- Clean C reconstruction of 0x00498410 (208 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498410..0x004984e0 (TU 101, GAME).
 * - Semantics: emit_bits (IJG libjpeg jcphuff). Packs `code` (low `size` bits) into a bit
 *   accumulator at +0x18/+0x1c and emits full bytes MSB-first to the output
 *   buffer at +0x10/+0x14, calling fn_4984e0 when the buffer is exhausted.
 *   If size==0, stores error 0x27 into cinfo->err->msg_code via +0x20 and calls
 *   cinfo->err->error_exit(cinfo). If +0x0c is set, returns without emitting.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 208/208 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct CInfo CInfo;

typedef struct ErrorMgr {
    void (__fastcall *error_exit)(CInfo *cinfo); /* +0x00 */
    char pad4[0x10];
    int msg_code;                                /* +0x14 */
} ErrorMgr;

struct CInfo {
    ErrorMgr *err;            /* +0x00 */
};

typedef struct BitWriter {
    char pad0[0x0c];
    int error;                /* +0x0c */
    unsigned char *ptr;       /* +0x10 */
    int remaining;            /* +0x14 */
    unsigned int bitBuf;      /* +0x18 */
    int bitCount;             /* +0x1c */
    CInfo *cinfo;             /* +0x20 */
} BitWriter;

extern void __fastcall fn_4984e0(BitWriter *bw);

void __fastcall t_498410(BitWriter *bw, unsigned int code, int size)
{
    int bitCount;
    unsigned int bitBuf;

    bitCount = bw->bitCount;
    if (size == 0) {
        bw->cinfo->err->msg_code = 0x27;
        bw->cinfo->err->error_exit(bw->cinfo);
    }

    if (bw->error == 0) {
        unsigned int mask;

        bitCount += size;
        mask = (1 << size) - 1;
        bitBuf = bw->bitBuf | ((code & mask) << (24 - bitCount));

        while (bitCount >= 8) {
            unsigned int b;
            b = (bitBuf >> 16) & 0xff;
            *bw->ptr = (unsigned char)b;
            bw->ptr++;
            bw->remaining--;
            if (bw->remaining == 0) {
                fn_4984e0(bw);
            }
            if (b == 0xff) {
                *bw->ptr = 0;
                bw->ptr++;
                bw->remaining--;
                if (bw->remaining == 0) {
                    fn_4984e0(bw);
                }
            }
            bitCount -= 8;
            bitBuf <<= 8;
        }
        bw->bitBuf = bitBuf;
        bw->bitCount = bitCount;
    }
}
