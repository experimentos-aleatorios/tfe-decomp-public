/*
 * probes/r_497aa0/cand.c -- Candidate for 0x00497aa0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497aa0..0x00497bff (351 B / 352 B span)
 * - Semantics: Huffman/RLE-style coefficient encoder. Encodes DC difference
 *   from *coeff - base using huff table, then encodes AC coefficients indexed
 *   by zigzag table g_004aad9c using huff table, emitting ZRL/EOB codes.
 *   Returns 1 on success, 0 if bit writer (fn_497c00) fails.
 * - Globals: g_004aad9c[63] zigzag index table.
 * - Callee: fn_497c00(ctx, value, bits) - bit writer, returns nonzero on success.
 */

typedef struct HuffTable {
    int codes[256];
    signed char sizes[256];
} HuffTable;

extern int g_004aad9c[63];
extern int __fastcall fn_497c00(void *ctx, int value, int bits);

int __fastcall t_497aa0(void *ctx, short *coeff, int base, HuffTable *dcTable, HuffTable *acTable)
{
    int diff;
    int absDiff;
    int nbits;
    int zeroCount;
    int i;
    int val;
    int adjVal;
    int nbits2;
    int sym;

    diff = *coeff - base;
    absDiff = diff;
    if (diff < 0) {
        absDiff = -diff;
        diff--;
    }

    nbits = 0;
    if (absDiff != 0) {
        do {
            nbits++;
            absDiff >>= 1;
        } while (absDiff != 0);
    }

    if (!fn_497c00(ctx, dcTable->codes[nbits], dcTable->sizes[nbits]))
        return 0;

    if (nbits != 0) {
        if (!fn_497c00(ctx, diff, nbits))
            return 0;
    }

    zeroCount = 0;
    for (i = 0; i < 63; i++) {
        val = coeff[g_004aad9c[i]];
        if (val == 0) {
            zeroCount++;
        } else {
            while (zeroCount > 15) {
                if (!fn_497c00(ctx, acTable->codes[240], acTable->sizes[240]))
                    return 0;
                zeroCount -= 16;
            }

            adjVal = val;
            if (val < 0) {
                val = -val;
                adjVal--;
            }

            nbits2 = 1;
            val >>= 1;
            while (val != 0) {
                nbits2++;
                val >>= 1;
            }

            sym = (zeroCount << 4) + nbits2;
            if (!fn_497c00(ctx, acTable->codes[sym], acTable->sizes[sym]))
                return 0;
            if (!fn_497c00(ctx, adjVal, nbits2))
                return 0;
            zeroCount = 0;
        }
    }

    if (zeroCount > 0) {
        if (!fn_497c00(ctx, acTable->codes[0], acTable->sizes[0]))
            return 0;
    }

    return 1;
}
