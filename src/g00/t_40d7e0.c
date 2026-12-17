/*
 * probes/r_40d7e0/READABLE.c -- Clean C reconstruction of 0x0040d7e0 (98 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040d7e0 (TU 0, GAME region), leaf function with 4 direct callers.
 * - Semantics: consumes one entry from a context's entry table if the current index
 *   is in range and the entry's limit is <= threshold; writes out the limit, two
 *   data words, advances the index, and returns 1; otherwise returns 0.
 * - Inputs: ctx (ECX) holds a count byte and an entries pointer; idx (EDX) is a
 *   short index; threshold and three short output pointers arrive on the stack.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry {
    short v0;
    short limit;
    short v1;
    short pad;
} Entry;

typedef struct Ctx {
    unsigned char pad0[3];
    unsigned char count;
    unsigned char pad1[0x10];
    Entry *entries;
} Ctx;

int __fastcall t_40d7e0(Ctx *ctx, short *idx, short threshold,
                         short *outLimit, short *out0, short *out1)
{
    short lim;

    if (ctx->count != 0 && *idx < ctx->count) {
        lim = ctx->entries[*idx].limit;
        *outLimit = lim;
        if (lim <= threshold) {
            *out0 = ctx->entries[*idx].v0;
            *out1 = ctx->entries[*idx].v1;
            (*idx)++;
            return 1;
        }
    }
    return 0;
}
