/*
 * probes/r_499010/READABLE.c -- Clean C reconstruction of 0x00499010
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499010..0x004991b9 (TU 101, 425 B code / 432 B span, GAME).
 * - Semantics: forward_DCT_float-style block transform & quantization in jcdctmgr:
 *   iterates over `blocks` 8x8 blocks starting at (offs + idx, base), subtracts
 *   0x80 and converts to float, calls ctx->fn(m), multiplies by float quant
 *   table ctx->tbl[ref->idx], rounds via `(int)(val - (-16384.5f)) - 16384`
 *   using g_004aafa8, and stores 64 shorts to dst.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (432/432 B span, 0 differing bytes, 2 relocs),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct MdecCtx {
    unsigned char pad0[0x1c];
    void (__fastcall *fn)(float *m); /* 0x1c: 8x8 forward float DCT */
    float *tbl[4];                   /* 0x20: quant matrix per slot */
} MdecCtx;

typedef struct MdecRef {
    unsigned char pad0[0x10];
    int idx; /* 0x10 */
} MdecRef;

typedef struct MdecState {
    unsigned char pad0[0x160];
    MdecCtx *ctx; /* 0x160 */
} MdecState;

extern const float g_004aafa8;

void __fastcall t_499010(MdecState *self, MdecRef *ref, unsigned char **offs, short *dst,
                         int idx, unsigned int base, unsigned blocks)
{
    float m[64];
    MdecCtx *ctx = self->ctx;
    void (__fastcall *fn)(float *) = ctx->fn;
    float *q = ctx->tbl[ref->idx];
    unsigned n;
    int i, j;

    offs += idx;
    if (blocks > 0) {
        n = blocks;
        do {
            float *w = m;
            for (j = 0; j < 8; j++) {
                const unsigned char *p = offs[j] + base;
                *w++ = (float)(*p++ - 0x80);
                *w++ = (float)(*p++ - 0x80);
                *w++ = (float)(*p++ - 0x80);
                *w++ = (float)(*p++ - 0x80);
                *w++ = (float)(*p++ - 0x80);
                *w++ = (float)(*p++ - 0x80);
                *w++ = (float)(*p++ - 0x80);
                *w++ = (float)(*p++ - 0x80);
            }
            fn(m);
            for (i = 0; i < 64; i++)
                dst[i] = (short)((int)(q[i] * m[i] - g_004aafa8) - 0x4000);
            dst += 64;
            base += 8;
        } while (--n);
    }
}
