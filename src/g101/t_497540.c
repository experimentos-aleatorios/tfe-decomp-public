/*
 * PORT NOTES for 0x00497540 (TU 101, 575 B code / 576 B span)
 *
 * IJG JPEG Huffman bit-length builder (jpeg_gen_optimal_table).
 * MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#pragma intrinsic(memset)

typedef struct ErrInner {
    void (__fastcall *err_fn)(void *ctx);
    int pad[4];
    int err_code;
} ErrInner;

typedef struct ErrOuter {
    ErrInner *inner;
} ErrOuter;

typedef struct HuffOut {
    unsigned char bits[17];
    unsigned char syms[256];
    int field_114;
} HuffOut;

void __fastcall t_497540(ErrOuter *ctx, HuffOut *out, int *freq)
{
    unsigned char bits[33];
    int len[257];
    int parent[257];
    int i, j, p;
    int c1, c2;
    int v1, v2;

    memset(bits, 0, sizeof(bits));
    memset(len, 0, sizeof(len));
    memset(parent, -1, sizeof(parent));

    freq[256] = 1;

    while (1) {
        c1 = -1;
        v1 = 1000000000;
        for (i = 0; i <= 256; i++) {
            if (freq[i] != 0 && freq[i] <= v1) {
                v1 = freq[i];
                c1 = i;
            }
        }
        c2 = -1;
        v2 = 1000000000;
        for (i = 0; i <= 256; i++) {
            if (freq[i] != 0 && freq[i] <= v2 && i != c1) {
                v2 = freq[i];
                c2 = i;
            }
        }
        if (c2 < 0)
            break;

        freq[c1] += freq[c2];
        len[c1]++;

        freq[c2] = 0;

        while (parent[c1] >= 0) {
            c1 = parent[c1];
            len[c1]++;
        }
        parent[c1] = c2;

        len[c2]++;
        while (parent[c2] >= 0) {
            c2 = parent[c2];
            len[c2]++;
        }
    }

    for (i = 0; i < 257; i++) {
        if (len[i] != 0) {
            if (len[i] > 32) {
                ctx->inner->err_code = 38;
                ctx->inner->err_fn(ctx);
            }
            bits[len[i]]++;
        }
    }

    {
        int k;
        for (k = 32; k > 16; k--) {
            while (bits[k] > 0) {
                int j;
                j = k - 2;
                while (bits[j] == 0)
                    j--;
                bits[k] -= 2;
                bits[k - 1]++;
                bits[j + 1] += 2;
                bits[j]--;
            }
        }

        while (bits[k] == 0)
            k--;
        bits[k]--;

        memcpy(out->bits, bits, sizeof(out->bits));
    }

    {
        int i, j, p;
        p = 0;
        for (i = 1; i <= 32; i++) {
            for (j = 0; j <= 255; j++) {
                if (len[j] == i) {
                    out->syms[p++] = (unsigned char)j;
                }
            }
        }
        out->field_114 = 0;
    }
}
