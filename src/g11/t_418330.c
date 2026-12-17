/*
 * src/g11/t_418330.c -- Clean C reconstruction of 0x00418330 (1959 B code / 1968 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00418330..0x00418AE0 (TU 11, GAME).
 * - Semantics: Particle/debris emitter updater & renderer. When g_00a605e0.totalCount != 0,
 *   iterates over all 16 emitter slots in the contiguous 0x89c8-byte ParticleSys global
 *   (matching t_414ab0 memset size and t_433f00 SlotTable layout). For each active emitter,
 *   computes its view-space matrix (mat84) and per-frame spin matrix (matA4), advances its
 *   tagged particles (culling any particle whose v[0].vx falls below the emitter floor
 *   threshold), integrates particle velocities and gravity (p2->vx -= 3), rotates all four
 *   corners around their centroid, and submits double-sided textured quads (POLY_FT4, code
 *   0x2c) or triangles (POLY_FT3, code 0x24) into the ordering table g_00a2d814.
 * - Compiler forensics: Eliminating the synthetic Frame struct and using the unified
 *   ParticleSys struct lets MSVC 5.0 Pass 10 strength-reduce both the 3-pointer outer loop
 *   and the 3-pointer inner loop (exact 0xd4 frame, 79/79 relocs), while symmetric int
 *   centroid sums (sumX/sumY/sumZ) align Pass-2 sk=3 HASH16 tie-breaks (base%32 == 8)
 *   to 0 differing bytes.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct SVector {
    short vx, vy, vz, pad;
} SVector;

typedef struct VECTOR {
    int vx, vy, vz, pad;
} VECTOR;

typedef struct MATRIX {
    short m[3][3];
    short pad;
    int t[3];
} MATRIX;

typedef struct ParticleRec {
    int f00;
    int f04;
    int f08;
    short f0c;
    short f0e;
    unsigned short active;
    unsigned short emitter;
} ParticleRec;

typedef struct ParticleQuad {
    SVector v[4];
} ParticleQuad;

typedef struct ParticleVel {
    int vx, vy, vz, pad;
} ParticleVel;

typedef struct ParticleSys {
    ParticleRec s0[512];   /* +0x0000 = 0x00a605e0 */
    ParticleQuad s1[512];  /* +0x2800 = 0x00a62de0 */
    ParticleVel s2[512];   /* +0x6800 = 0x00a66de0 */
    SVector pos[16];       /* +0x8800 = 0x00a68de0 */
    SVector rot[16];       /* +0x8880 = 0x00a68e60 */
    int f1[16];            /* +0x8900 = 0x00a68ee0 */
    int f2[16];            /* +0x8940 = 0x00a68f20 */
    short used[16];        /* +0x8980 = 0x00a68f60 */
    short thresh[16];      /* +0x89a0 = 0x00a68f80 */
    int totalCount;        /* +0x89c0 = 0x00a68fa0 */
    int pad89c4;           /* +0x89c4 = 0x00a68fa4 */
} ParticleSys;

typedef struct POLY_FT4 {
    unsigned int tag;
    union {
        int rgb_code;
        struct { unsigned char r0, g0, b0, code; } c;
    } color;
    short x0, y0;
    int uv0_clut;
    short x1, y1;
    int uv1_tpage;
    short x2, y2;
    short uv2;
    short pad1e;
    short x3, y3;
    short uv3;
    short pad26;
} POLY_FT4;

typedef struct POLY_FT3 {
    unsigned int tag;
    union {
        int rgb_code;
        struct { unsigned char r0, g0, b0, code; } c;
    } color;
    short x0, y0;
    int uv0_clut;
    short x1, y1;
    int uv1_tpage;
    short x2, y2;
    short uv2;
    short pad1e;
} POLY_FT3;

extern int __fastcall fn_459280(SVector *in, VECTOR *out, int *out2);
extern MATRIX *__fastcall fn_458810(MATRIX *m0, MATRIX *m1, MATRIX *m2);
extern int __fastcall fn_458de0(SVector *va, SVector *vb, SVector *v1, SVector *v2,
                                void *out1, void *out2, void *out3, void *out4,
                                void *unused5, int *out5, int *out6);
extern void __fastcall fn_454d20(void *head, void *p);
extern void __fastcall fn_44e6f0(SVector *v, MATRIX *ctx);
extern void __fastcall fn_4585e0(MATRIX *p);
extern void __fastcall fn_458630(MATRIX *p);
extern int __fastcall fn_458c60(SVector *p1, SVector *p2, SVector *p3,
                                void *o1, void *o2, void *o3,
                                void *unused7, int *avgOut, int *flagOut);

extern ParticleSys g_00a605e0;
extern MATRIX g_00a5c680;
extern POLY_FT4 *g_00a2d7cc;
extern POLY_FT3 *g_00a2d7d0;
extern int g_00a2d7e0;
extern int g_00a2d7e4;
extern int *g_00a2d814;

void __fastcall t_418330(void)
{
    MATRIX matC4;
    MATRIX matA4;
    MATRIX mat84;
    SVector avg;
    SVector rot;
    SVector q3;
    SVector q2;
    SVector q1;
    SVector q0;
    VECTOR trans;
    int scratch2c;
    SVector vec;
    int scratch20;
    int avgOut;
    int i;
    int innerCount;
    int count;
    short threshold;

    if (g_00a605e0.totalCount == 0) {
        return;
    }

    for (i = 0; i < 16; i++) {
        count = g_00a605e0.used[i];
        if (count != 0) {
            fn_4585e0(&g_00a5c680);
            fn_458630(&g_00a5c680);
            fn_459280(&g_00a605e0.pos[i], (VECTOR *)mat84.t, &scratch2c);
            fn_44e6f0(&g_00a605e0.rot[i], &matC4);
            fn_458810(&g_00a5c680, &matC4, &mat84);
            fn_4585e0(&mat84);
            fn_458630(&mat84);

            threshold = g_00a605e0.thresh[i];
            {
                short angle = (short)g_00a605e0.f1[i];
                rot.vx = (short)(angle * 2);
                rot.vy = (short)(angle * 4);
                rot.vz = (short)(angle * 16);
            }
            fn_44e6f0(&rot, &matA4);

            g_00a605e0.f1[i] += g_00a605e0.f2[i];
            innerCount = 0;

            if (count > 0) {
                ParticleRec *p0 = g_00a605e0.s0;
                ParticleQuad *p1 = g_00a605e0.s1;
                ParticleVel *p2 = g_00a605e0.s2;
                do {
                    if (p0->active != 0 && p0->emitter == i) {
                        innerCount++;
                        if (p1->v[0].vx < threshold) {
                            p0->active = 0;
                            g_00a605e0.totalCount--;
                            g_00a605e0.used[i]--;
                        } else {
                            int r;

                            p1->v[0].vx += (short)p2->vx;
                            p1->v[1].vx += (short)p2->vx;
                            p1->v[2].vx += (short)p2->vx;
                            p1->v[3].vx += (short)p2->vx;
                            p1->v[0].vy += (short)p2->vy;
                            p1->v[1].vy += (short)p2->vy;
                            p1->v[2].vy += (short)p2->vy;
                            p1->v[3].vy += (short)p2->vy;
                            p1->v[0].vz += (short)p2->vz;
                            p1->v[1].vz += (short)p2->vz;
                            p1->v[2].vz += (short)p2->vz;
                            p1->v[3].vz += (short)p2->vz;
                            p2->vx -= 3;

                            if ((unsigned char)p0->active & 1) {
                                int sumX = p1->v[0].vx + p1->v[1].vx + p1->v[2].vx + p1->v[3].vx;
                                int sumY = p1->v[0].vy + p1->v[1].vy + p1->v[2].vy + p1->v[3].vy;
                                int sumZ = p1->v[0].vz + p1->v[1].vz + p1->v[2].vz + p1->v[3].vz;
                                avg.vx = (short)(sumX >> 2);
                                avg.vy = (short)(sumY >> 2);
                                avg.vz = (short)(sumZ >> 2);
                            } else {
                                int sumX = p1->v[0].vx + p1->v[1].vx + p1->v[2].vx * 2;
                                int sumY = p1->v[0].vy + p1->v[1].vy + p1->v[2].vy * 2;
                                int sumZ = p1->v[0].vz + p1->v[1].vz + p1->v[2].vz * 2;
                                avg.vx = (short)(sumX >> 2);
                                avg.vy = (short)(sumY >> 2);
                                avg.vz = (short)(sumZ >> 2);
                            }

                            fn_4585e0(&matA4);
                            fn_458630(&matA4);

                            vec.vx = (short)(p1->v[0].vx - avg.vx);
                            vec.vy = (short)(p1->v[0].vy - avg.vy);
                            vec.vz = (short)(p1->v[0].vz - avg.vz);
                            fn_459280(&vec, &trans, &scratch20);
                            q0.vx = (short)(avg.vx + trans.vx);
                            q0.vy = (short)(avg.vy + trans.vy);
                            q0.vz = (short)(avg.vz + trans.vz);

                            vec.vx = (short)(p1->v[1].vx - avg.vx);
                            vec.vy = (short)(p1->v[1].vy - avg.vy);
                            vec.vz = (short)(p1->v[1].vz - avg.vz);
                            fn_459280(&vec, &trans, &scratch20);
                            q1.vx = (short)(avg.vx + trans.vx);
                            q1.vy = (short)(avg.vy + trans.vy);
                            q1.vz = (short)(avg.vz + trans.vz);

                            vec.vx = (short)(p1->v[2].vx - avg.vx);
                            vec.vy = (short)(p1->v[2].vy - avg.vy);
                            vec.vz = (short)(p1->v[2].vz - avg.vz);
                            fn_459280(&vec, &trans, &scratch20);
                            q2.vx = (short)(avg.vx + trans.vx);
                            q2.vy = (short)(avg.vy + trans.vy);
                            q2.vz = (short)(avg.vz + trans.vz);

                            vec.vx = (short)(p1->v[3].vx - avg.vx);
                            vec.vy = (short)(p1->v[3].vy - avg.vy);
                            vec.vz = (short)(p1->v[3].vz - avg.vz);
                            fn_459280(&vec, &trans, &scratch20);
                            q3.vx = (short)(avg.vx + trans.vx);
                            q3.vy = (short)(avg.vy + trans.vy);
                            q3.vz = (short)(avg.vz + trans.vz);

                            fn_4585e0(&mat84);
                            fn_458630(&mat84);

                            if ((unsigned char)p0->active & 1) {
                                r = fn_458de0(&q0, &q1, &q3, &q2,
                                              &g_00a2d7cc->x0, &g_00a2d7cc->x1,
                                              &g_00a2d7cc->x2, &g_00a2d7cc->x3,
                                              &scratch20, &avgOut, &scratch2c);
                                if (r > 0) {
                                    if (g_00a2d7e4 != 0x310) {
                                        if (avgOut < 0) avgOut = 0;
                                        if (avgOut > 0x7ff) avgOut = 0x7ff;
                                        g_00a2d7cc->color.c.code = 0x2c;
                                        g_00a2d7cc->uv0_clut = p0->f04;
                                        g_00a2d7cc->uv1_tpage = p0->f08;
                                        g_00a2d7cc->uv3 = p0->f0e;
                                        g_00a2d7cc->uv2 = p0->f0c;
                                        g_00a2d7cc->color.rgb_code = p0->f00;
                                        fn_454d20(g_00a2d814 + avgOut, g_00a2d7cc);
                                        g_00a2d7cc++;
                                        g_00a2d7e4++;
                                    }
                                } else {
                                    r = fn_458de0(&q1, &q0, &q2, &q3,
                                                  &g_00a2d7cc->x1, &g_00a2d7cc->x0,
                                                  &g_00a2d7cc->x3, &g_00a2d7cc->x2,
                                                  &scratch20, &avgOut, &scratch2c);
                                    if (r > 0 && g_00a2d7e4 != 0x310) {
                                        if (avgOut < 0) avgOut = 0;
                                        if (avgOut > 0x7ff) avgOut = 0x7ff;
                                        g_00a2d7cc->color.c.code = 0x2c;
                                        g_00a2d7cc->uv0_clut = p0->f04;
                                        g_00a2d7cc->uv1_tpage = p0->f08;
                                        g_00a2d7cc->uv3 = p0->f0c;
                                        g_00a2d7cc->uv2 = p0->f0e;
                                        g_00a2d7cc->color.rgb_code = p0->f00;
                                        fn_454d20(g_00a2d814 + avgOut, g_00a2d7cc);
                                        g_00a2d7cc++;
                                        g_00a2d7e4++;
                                    }
                                }
                            } else {
                                r = fn_458c60(&q0, &q1, &q2,
                                              &g_00a2d7d0->x0, &g_00a2d7d0->x1, &g_00a2d7d0->x2,
                                              &scratch20, &avgOut, &scratch2c);
                                if (r > 0) {
                                    if (g_00a2d7e0 != 0x280) {
                                        if (avgOut < 0) avgOut = 0;
                                        if (avgOut > 0x7ff) avgOut = 0x7ff;
                                        g_00a2d7d0->color.c.code = 0x24;
                                        g_00a2d7d0->uv0_clut = p0->f04;
                                        g_00a2d7d0->uv1_tpage = p0->f08;
                                        g_00a2d7d0->uv2 = p0->f0c;
                                        g_00a2d7d0->color.rgb_code = p0->f00;
                                        fn_454d20(g_00a2d814 + avgOut, g_00a2d7d0);
                                        g_00a2d7d0++;
                                        g_00a2d7e0++;
                                    }
                                } else {
                                    r = fn_458c60(&q0, &q2, &q1,
                                                  &g_00a2d7d0->x0, &g_00a2d7d0->x2, &g_00a2d7d0->x1,
                                                  &scratch20, &avgOut, &scratch2c);
                                    if (r > 0 && g_00a2d7e0 != 0x280) {
                                        if (avgOut < 0) avgOut = 0;
                                        if (avgOut > 0x7ff) avgOut = 0x7ff;
                                        g_00a2d7d0->color.c.code = 0x24;
                                        g_00a2d7d0->uv0_clut = p0->f04;
                                        g_00a2d7d0->uv1_tpage = p0->f08;
                                        g_00a2d7d0->uv2 = p0->f0c;
                                        g_00a2d7d0->color.rgb_code = p0->f00;
                                        fn_454d20(g_00a2d814 + avgOut, g_00a2d7d0);
                                        g_00a2d7d0++;
                                        g_00a2d7e0++;
                                    }
                                }
                            }
                        }
                    }
                    p0++;
                    p1++;
                    p2++;
                } while (innerCount < count);
            }
        }
    }
}
