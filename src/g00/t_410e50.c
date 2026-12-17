/*
 * src/g00/t_410e50.c -- Clean C reconstruction of 0x00410e50 (32 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00410e50..0x00410e70 (TU 0, GAME).
 * - Semantics: Given a context struct (ecx) and a value (edx), if the flag bit 0x10000000
 *   is not set in ctx->flags, store value into ctx->inner->sub->f14/f18 and set the flag.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Sub_410e50 {
    unsigned char pad0[0x14];
    int f14;
    int f18;
} Sub_410e50;

typedef struct Inner_410e50 {
    unsigned char pad0[8];
    Sub_410e50 *sub;
} Inner_410e50;

typedef struct Ctx_410e50 {
    Inner_410e50 *inner;
    unsigned char pad1[0x24];
    int flags;
} Ctx_410e50;

void __fastcall t_410e50(Ctx_410e50 *ctx, int value)
{
    Inner_410e50 *m = ctx->inner;
    int flags = ctx->flags;
    Sub_410e50 *n = m->sub;
    if (!(flags & 0x10000000)) {
        n->f14 = value;
        n->f18 = value;
        ctx->flags |= 0x10000000;
    }
}
