#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00486750..0x00486864 (TU 83, 276 B / 288 B span).
 * Two-step pixel combine at offsets 0 and 2 of index*4.
 * __fastcall(ecx=n, edx=sh1), 12 stack args, ret 0x30.
 */
extern unsigned int g_004c1aa8[];
extern unsigned int *g_00a8448c;

void __fastcall t_486750(unsigned int n, unsigned int sh1,
    unsigned int sh2, unsigned int sh3,
    unsigned char *s2, unsigned char *s3, unsigned char *s1,
    unsigned int *out_s, unsigned int *out_a, unsigned int *out_b,
    unsigned int *out_w, unsigned int *out_d,
    unsigned int *tblA, unsigned int *tblB)
{
    *out_s = s1[n * 4];
    *out_a = g_004c1aa8[tblA[*out_s] + s3[n * 4]];
    *out_b = g_004c1aa8[tblB[*out_s] + s2[n * 4]];
    *out_d = g_00a8448c[(*out_b << sh3) | (*out_a << sh2) | (*out_s << sh1)];

    *out_s = s1[n * 4 + 2];
    *out_a = g_004c1aa8[tblA[*out_s] + s3[n * 4 + 2]];
    *out_b = g_004c1aa8[tblB[*out_s] + s2[n * 4 + 2]];
    *out_d += g_00a8448c[(*out_b << sh3) | (*out_s << sh1) | (*out_a << sh2)] << 16;
    out_w[n] = *out_d;
}
