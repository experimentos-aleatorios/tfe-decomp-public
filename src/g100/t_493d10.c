/*
 * probes/r_493d10/cand.c -- Clean C reconstruction of 0x00493d10
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493d10..0x00493de0 (204 B code / 208 B span)
 * - Semantics: Ensures a per-index glyph/char table is emitted. Looks up
 *   a cached buffer at ctx+0x40[index]; if missing, reports error 0x33 via
 *   vtable call. Scans 64 words to detect wide (>0xFF) entries. If the
 *   buffer hasn't been emitted (flag at +0x80 == 0), emits header bytes
 *   via fn_493a40/493a60/493a00, then emits 64 indexed words from the
 *   global index table at 0x004aad98, and marks the buffer emitted.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct CtxObj {
    void (__fastcall *fn0)(void *self);
    unsigned char pad4[0x10];
    int errCode;                /* +0x14 */
    int errIndex;               /* +0x18 */
} CtxObj;

typedef struct Ctx {
    CtxObj *obj;                /* +0x00 */
    unsigned char pad4[0x3C];   /* +0x04 */
    unsigned short *bufs[1];    /* +0x40, indexed by arg */
} Ctx;

typedef struct GlyphBuf {
    unsigned short data[64];    /* +0x00 */
    int emitted;                /* +0x80 */
} GlyphBuf;

extern int g_004aad98[64];

extern void __fastcall fn_493a00(Ctx *ctx, int val);
extern void __fastcall fn_493a40(Ctx *ctx, int val);
extern void __fastcall fn_493a60(Ctx *ctx, int val);

int __fastcall t_493d10(Ctx *ctx, int index)
{
    GlyphBuf *buf;
    int wide;
    int i;
    int *p;

    buf = (GlyphBuf *)ctx->bufs[index];
    if (buf == 0) {
        ctx->obj->errCode = 0x33;
        ctx->obj->errIndex = index;
        ctx->obj->fn0(ctx);
    }

    wide = 0;
    {
        unsigned short *s = buf->data;
        for (i = 0x40; i != 0; i--) {
            if (*s > 0xFF)
                wide = 1;
            s++;
        }
    }

    if (buf->emitted == 0) {
        fn_493a40(ctx, 0xDB);
        fn_493a60(ctx, wide ? 0x83 : 0x43);
        fn_493a00(ctx, index + (wide << 4));

        p = g_004aad98;
        while ((int)p < (int)(g_004aad98 + 64)) {
            unsigned int v;
            v = buf->data[*p];
            if (wide)
                fn_493a00(ctx, v >> 8);
            fn_493a00(ctx, v & 0xFF);
            p++;
        }

        buf->emitted = 1;
    }

    return wide;
}
