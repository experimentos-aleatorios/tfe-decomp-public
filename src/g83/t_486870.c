#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00486870..0x00486ccf (1109 B code / 1120 B span), TU 83.
 * Semantics: six unrolled steps over byte offsets 0,2,4,6,8,10. Each step
 * reads bytes from s1/s2/s3, does two g_004c1aa8 lookups via tblA/tblB,
 * composes three shifted fields into a g_00a8448c lookup, and updates *out_d.
 * Odd steps fold the result into out_w[i] with a 16-bit shift and add to *out_d.
 * Finally fn_486750 is called seven times (ecx=3..9).
 * Calling convention: __fastcall (ecx=sh1, edx=sh2), 11 stack args, ret 0x2c.
 * BREAKTHROUGH: stack arg order is sh3,s2,s3,s1,out_s,out_a,out_b,out_w,
 * out_d,tblA,tblB; fn_486750 takes sh2,sh3,s2,s3,s1 (in that order) after
 * its two fastcall args.
 */

extern unsigned int *g_00a8448c;
extern unsigned int g_004c1aa8[];

extern void __fastcall fn_486750(unsigned int n, unsigned int sh1,
    unsigned int sh2, unsigned int sh3, unsigned char *s3,
    unsigned char *s2, unsigned char *s1, unsigned int *out_s,
    unsigned int *out_a, unsigned int *out_b, unsigned int *out_w,
    unsigned int *out_d, unsigned int *tblA, unsigned int *tblB);

void __fastcall t_486870(unsigned int sh1, unsigned int sh2,
    unsigned int sh3, unsigned char *s2, unsigned char *s3,
    unsigned char *s1, unsigned int *out_s, unsigned int *out_a,
    unsigned int *out_b, unsigned int *out_w, unsigned int *out_d,
    unsigned int *tblA, unsigned int *tblB)
{
    /* offset 0 */
    *out_s = s1[0];
    *out_a = g_004c1aa8[tblA[*out_s] + s3[0]];
    *out_b = g_004c1aa8[tblB[*out_s] + s2[0]];
    *out_d = g_00a8448c[(*out_b << sh3) | (*out_s << sh1) | (*out_a << sh2)];

    /* offset 2 */
    *out_s = s1[2];
    *out_a = g_004c1aa8[tblA[*out_s] + s3[2]];
    *out_b = g_004c1aa8[tblB[*out_s] + s2[2]];
    *out_d += g_00a8448c[(*out_b << sh3) | (*out_s << sh1) | (*out_a << sh2)] << 16;
    out_w[0] = *out_d;

    /* offset 4 */
    *out_s = s1[4];
    *out_a = g_004c1aa8[tblA[*out_s] + s3[4]];
    *out_b = g_004c1aa8[tblB[*out_s] + s2[4]];
    *out_d = g_00a8448c[(*out_b << sh3) | (*out_s << sh1) | (*out_a << sh2)];

    /* offset 6 */
    *out_s = s1[6];
    *out_a = g_004c1aa8[tblA[*out_s] + s3[6]];
    *out_b = g_004c1aa8[tblB[*out_s] + s2[6]];
    *out_d += g_00a8448c[(*out_b << sh3) | (*out_s << sh1) | (*out_a << sh2)] << 16;
    out_w[1] = *out_d;

    /* offset 8 */
    *out_s = s1[8];
    *out_a = g_004c1aa8[tblA[*out_s] + s3[8]];
    *out_b = g_004c1aa8[tblB[*out_s] + s2[8]];
    *out_d = g_00a8448c[(*out_b << sh3) | (*out_s << sh1) | (*out_a << sh2)];

    /* offset 10 */
    *out_s = s1[10];
    *out_a = g_004c1aa8[tblA[*out_s] + s3[10]];
    *out_b = g_004c1aa8[tblB[*out_s] + s2[10]];
    *out_d += g_00a8448c[(*out_b << sh3) | (*out_s << sh1) | (*out_a << sh2)] << 16;
    out_w[2] = *out_d;

    fn_486750(3, sh1, sh2, sh3, s2, s3, s1, out_s, out_a, out_b, out_w, out_d, tblA, tblB);
    fn_486750(4, sh1, sh2, sh3, s2, s3, s1, out_s, out_a, out_b, out_w, out_d, tblA, tblB);
    fn_486750(5, sh1, sh2, sh3, s2, s3, s1, out_s, out_a, out_b, out_w, out_d, tblA, tblB);
    fn_486750(6, sh1, sh2, sh3, s2, s3, s1, out_s, out_a, out_b, out_w, out_d, tblA, tblB);
    fn_486750(7, sh1, sh2, sh3, s2, s3, s1, out_s, out_a, out_b, out_w, out_d, tblA, tblB);
    fn_486750(8, sh1, sh2, sh3, s2, s3, s1, out_s, out_a, out_b, out_w, out_d, tblA, tblB);
    fn_486750(9, sh1, sh2, sh3, s2, s3, s1, out_s, out_a, out_b, out_w, out_d, tblA, tblB);
}
