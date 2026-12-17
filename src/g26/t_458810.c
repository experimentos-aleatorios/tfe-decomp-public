#include <windows.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * probes/r_458810/DRAFT.c -- Clean C draft of 0x00458810 (519 B code / 528 B span, TU 26)
 *
 * Status: 528/528 B span, 20 B diff (first=+0x163), 55 relocs, lawcheck CLEAN, PLANT OK.
 * Notes: Changed loop indices i,j to signed `int` (fixes +0x29 jb->jl) and extracted
 *   col-2 matmul to static __inline `inl_458780` (+0x000..+0x162 exact). Remaining 20 B
 *   diff is operand/register scheduling in the inlined col-2 matmul (+0x163..+0x1df)
 *   and epilogue store register rotation (+0x1df..+0x1fb). permuter.py (120 compiles)
 *   did not improve past 20 B.
 */

typedef struct MATRIX {
    short m[3][3];
    short pad;
    int t[3];
} MATRIX;

typedef struct Vec3s {
    short x;
    short pad0;
    short y;
    short pad1;
    short z;
    short pad2;
} Vec3s;

typedef struct GteRegs {
    short ir1;
    short ir2;
    short ir3;
    short pad;
    union {
        int i;
        short s;
    } mac[3];
} GteRegs;

extern GteRegs g_00546b7c;
extern short g_00546bd8[3][3];
extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;

extern void __fastcall fn_40bd90(void *m, Vec3s *v, int *out);
extern void __fastcall fn_44ef00(void);

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

static __inline void __fastcall inl_458780(const Mat3x3s *m, const short *vec, int *out)
{
    out[0] = (m->m00 * vec[0] + m->m01 * vec[1] + m->m02 * vec[2]) >> 12;
    out[1] = (m->m10 * vec[0] + m->m11 * vec[1] + m->m12 * vec[2]) >> 12;
    out[2] = (m->m20 * vec[0] + m->m21 * vec[1] + m->m22 * vec[2]) >> 12;
}

MATRIX *__fastcall t_458810(MATRIX *m0, MATRIX *m1, MATRIX *m2)
{
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            g_00546bd8[i][j] = m0->m[i][j];
        }
    }

    g_00546c38 = m0->t[0];
    g_00546c3c = m0->t[1];
    g_00546c40 = m0->t[2];

    g_00546b7c.ir1 = m1->m[0][0];
    g_00546b7c.ir2 = m1->m[1][0];
    g_00546b7c.ir3 = m1->m[2][0];
    fn_40bd90(g_00546bd8, (Vec3s *)&g_00546b7c.ir1, &g_00546b7c.mac[0].i);
    g_00546b7c.ir1 = g_00546b7c.mac[0].s;
    g_00546b7c.ir2 = g_00546b7c.mac[1].s;
    g_00546b7c.ir3 = g_00546b7c.mac[2].s;
    m2->m[0][0] = g_00546b7c.ir1;
    m2->m[1][0] = g_00546b7c.ir2;
    m2->m[2][0] = g_00546b7c.ir3;

    g_00546b7c.ir1 = m1->m[0][1];
    g_00546b7c.ir2 = m1->m[1][1];
    g_00546b7c.ir3 = m1->m[2][1];
    fn_40bd90(g_00546bd8, (Vec3s *)&g_00546b7c.ir1, &g_00546b7c.mac[0].i);
    g_00546b7c.ir1 = g_00546b7c.mac[0].s;
    g_00546b7c.ir2 = g_00546b7c.mac[1].s;
    g_00546b7c.ir3 = g_00546b7c.mac[2].s;
    m2->m[0][1] = g_00546b7c.ir1;
    m2->m[1][1] = g_00546b7c.ir2;
    m2->m[2][1] = g_00546b7c.ir3;

    g_00546b7c.ir1 = m1->m[0][2];
    g_00546b7c.ir2 = m1->m[1][2];
    g_00546b7c.ir3 = m1->m[2][2];
    inl_458780((const Mat3x3s *)g_00546bd8, &g_00546b7c.ir1, &g_00546b7c.mac[0].i);
    fn_44ef00();
    m2->m[0][2] = g_00546b7c.ir1;
    m2->m[1][2] = g_00546b7c.ir2;
    m2->m[2][2] = g_00546b7c.ir3;

    return m2;
}
