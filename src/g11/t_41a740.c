#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * src/g11/t_41a740.c -- Clean C reconstruction of 0x0041a740
 * PORT NOTES: particle update/draw loop. See structs below.
 */

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct ParticleVert {
    short vx;
    short vy;
    short vz;
    unsigned char col;
    unsigned char pad;
} ParticleVert;

typedef struct ParticleTri {
    ParticleVert v0;
    ParticleVert v1;
    ParticleVert v2;
} ParticleTri;

typedef struct ParticleVel {
    int vx;
    int vy;
    int vz;
    int pad;
} ParticleVel;

typedef struct ParticleVels {
    ParticleVel v0;
    ParticleVel v1;
    ParticleVel v2;
} ParticleVels;

typedef struct ParticleInfo {
    unsigned char pad0[8];
    short uv0;
    short uv1;
    short uv2;
    short padE;
    unsigned short attr;
    short active;
} ParticleInfo;

typedef struct PolyGT3 {
    unsigned int tag;
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0;
    short y0;
    short uv0;
    unsigned short clut;
    unsigned char r1;
    unsigned char g1;
    unsigned char b1;
    unsigned char pad13;
    short x1;
    short y1;
    short uv1;
    unsigned short tpage;
    unsigned char r2;
    unsigned char g2;
    unsigned char b2;
    unsigned char pad1f;
    short x2;
    short y2;
    short uv2;
    unsigned short pad26;
} PolyGT3;

typedef struct ParticleSys {
    ParticleInfo info[128];
    ParticleTri tri[128];
    ParticleVels vel[128];
    int pad2e00[4];
    int active_count;
} ParticleSys;

extern int g_00a2d7dc;
extern PolyGT3 *g_00a2d7f4;
extern int *g_00a2d814;
extern int g_00a2da50;
extern unsigned short g_00a31f94[][8];
extern char g_00a5c680[];
extern ParticleSys g_00a5c840;

extern void __fastcall fn_454d20(void *ot, PolyGT3 *p);
extern void __fastcall fn_4585e0(void *p);
extern void __fastcall fn_458630(void *p);
extern int __fastcall fn_458c60(SVector *p1, SVector *p2, SVector *p3, SVector *o1, SVector *o2, SVector *o3, int unused7, int *avgOut, int *flagOut);
extern int __fastcall fn_459ee0(void);

void __fastcall t_41a740(void)
{
    int avg;
    int count;
    int i;
    int result;
    int flag;
    int unused7;
    ParticleInfo *info;
    PolyGT3 *poly;
    ParticleVert *tri;
    ParticleVel *vel;

    count = g_00a2d7dc;
    poly = g_00a2d7f4;
    if (g_00a5c840.active_count != 0) {
        fn_4585e0(g_00a5c680);
        fn_458630(g_00a5c680);

        info = g_00a5c840.info;
        tri = &g_00a5c840.tri[0].v0;
        vel = &g_00a5c840.vel[0].v0;

        for (i = 0; i < 128; i++, info++, tri += 3, vel += 3) {
            if (info->active == 0) {
                continue;
            }
            if (tri[0].vy > 0) {
                info->active = 0;
                g_00a5c840.active_count--;
                continue;
            }

            vel[0].vy += 0x800;
            tri[0].vx += (short)(vel[0].vx >> 9);
            tri[0].vy += (short)(vel[0].vy >> 9);
            tri[0].vz += (short)(vel[0].vz >> 9);

            vel[1].vy += 0x800;
            tri[1].vx += (short)(vel[1].vx >> 9);
            tri[1].vy += (short)(vel[1].vy >> 9);
            tri[1].vz += (short)(vel[1].vz >> 9);

            vel[2].vy += 0x800;
            tri[2].vx += (short)(vel[2].vx >> 9);
            tri[2].vy += (short)(vel[2].vy >> 9);
            tri[2].vz += (short)(vel[2].vz >> 9);

            result = fn_458c60((SVector *)&tri[0], (SVector *)&tri[1], (SVector *)&tri[2],
                          (SVector *)&poly->x0, (SVector *)&poly->x1, (SVector *)&poly->x2,
                          (int)&unused7, &avg, &flag);
            if (result > 0 && count != 0x300) {
                if (avg < 0) {
                    avg = 0;
                }
                if (avg > 0x7ff) {
                    avg = 0x7ff;
                }

                poly->code = 0x34;
                poly->r0 = poly->b0 = poly->g0 = tri[0].col;
                poly->r1 = poly->b1 = poly->g1 = tri[1].col;
                poly->r2 = poly->b2 = poly->g2 = tri[2].col;
                poly->tpage = info->attr >> 12;

                if (fn_459ee0() != 0) {
                    poly->clut = g_00a31f94[info->attr & 0x3ff][0];
                } else if (g_00a2da50 != 0) {
                    int shade = avg - 381;
                    if (shade > 0) {
                        if (shade > 0x1c0) shade = 7;
                        else shade >>= 6;
                        poly->clut = g_00a31f94[info->attr & 0x3ff][shade];
                    } else {
                        poly->clut = g_00a31f94[info->attr & 0x3ff][0];
                    }
                } else {
                    poly->clut = g_00a31f94[info->attr & 0x3ff][0];
                }
                {
                    PolyGT3 *old;
                    poly->uv0 = info->uv0;
                    poly->uv1 = info->uv1;
                    poly->uv2 = info->uv2;
                    old = poly;
                    poly++;
                    fn_454d20(&g_00a2d814[avg], old);
                    count++;
                }
            }
        }

        g_00a2d7dc = count;
        g_00a2d7f4 = poly;
    }
}
