#include <windows.h>
/*
 * probes/r_446770/cand.c -- Clean C reconstruction of 0x00446770
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct VertXY {
    short vx;
    short vy;
} VertXY;

typedef struct Vert {
    VertXY xy;
    short vz;
    short pad;
} Vert;

typedef struct Quad446770 {
    u8 pad0[3];
    u8 flags;
    u32 uv0_clut;
    u32 uv1_tpage;
    u16 uv2;
    u8 v0;
    u8 v1;
    u16 uv3;
    u8 v3;
    u8 v2;
    u16 clut_idx;
    u16 pad16;
} Quad446770;

typedef struct Obj446770 {
    u8 pad0;
    u8 count;
    u8 pad2[0x16];
    Quad446770 *quads;
} Obj446770;

typedef struct PolyFT4 {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    VertXY p0;
    u16 uv0;
    u16 clut;
    VertXY p1;
    u16 uv1;
    u16 tpage;
    VertXY p2;
    u16 uv2;
    u16 pad1e;
    VertXY p3;
    u16 uv3;
    u16 pad26;
} PolyFT4;

extern void __fastcall fn_454d20(void *ot, PolyFT4 *p);
extern int __fastcall fn_459ee0(void);
extern void __fastcall fn_45f2c0(void);

extern SVector g_546b96[4];
extern int g_546bbc;
extern PolyFT4 *g_00a2d7cc;
extern int g_00a2d7e4;
extern int g_00a2da50;
extern u16 g_00a31f94[][8];

void __fastcall t_446770(Obj446770 *obj, Vert *verts, void **ot, u32 *colors, u8 flags, int shift)
{
    int count_out;
    PolyFT4 *poly;
    Quad446770 *q;
    u8 code_flags;
    int tpage_mask;
    int n;

    count_out = g_00a2d7e4;
    poly = g_00a2d7cc;
    q = obj->quads;

    code_flags = 0;
    tpage_mask = 0;
    if (flags & 2) {
        code_flags = 2;
        tpage_mask = 0x40;
    }
    if (flags & 1) {
        code_flags = 2;
        tpage_mask = 0x20;
    }

    for (n = obj->count; n > 0; n--) {
        int z;
        int band;
        int v0 = q->v0;
        int v1 = q->v1;
        int v2 = q->v2;
        VertXY p0;
        VertXY p1;
        VertXY p2;

        p2 = verts[v2].xy;
        p1 = verts[v1].xy;
        p0 = verts[v0].xy;

        g_546b96[0].vx = p0.vx;
        g_546b96[0].vy = p0.vy;
        g_546b96[1].vx = p1.vx;
        g_546b96[1].vy = p1.vy;
        g_546b96[2].vx = p2.vx;
        g_546b96[2].vy = p2.vy;
        fn_45f2c0();

        z = (verts[v2].vz + (verts[v0].vz + (verts[v1].vz + verts[q->v3].vz))) >> shift;
        if (z < 0) {
            z = 0;
        }
        if (z > 0x7ff) {
            z = 0x7ff;
        }

        if (g_546bbc > 0) {
            *(u32 *)&poly->p0 = *(u32 *)&verts[v0].xy;
            *(u32 *)&poly->p1 = *(u32 *)&verts[v1].xy;
            *(u32 *)&poly->p2 = *(u32 *)&verts[v2].xy;
            *(u32 *)&poly->p3 = *(u32 *)&verts[q->v3].xy;
            *(u32 *)&poly->uv0 = q->uv0_clut;
            *(u32 *)&poly->uv1 = q->uv1_tpage;
            poly->uv2 = q->uv2;
            poly->uv3 = q->uv3;
            poly->tpage |= (u16)tpage_mask;

            if (fn_459ee0() != 0) {
                band = 0;
                poly->clut = g_00a31f94[q->clut_idx][0];
            } else if (g_00a2da50 != 0 && (band = z - 0x17d) > 0) {
                if (band > 0x1c0) {
                    band = 7;
                } else {
                    band >>= 6;
                }
                poly->clut = g_00a31f94[q->clut_idx][band];
            } else {
                band = 0;
                poly->clut = g_00a31f94[q->clut_idx][0];
            }

            if (2 & (code_flags | q->flags)) {
                u32 *cp = colors;
                if (z > 0x17d) {
                    *(u32 *)&poly->r0 = cp[band];
                } else {
                    *(u32 *)&poly->r0 = cp[0];
                }
            } else {
                *(u32 *)&poly->r0 = colors[0];
            }
            poly->code = (u8)(code_flags | q->flags);
            fn_454d20(&ot[z], poly);
            poly++;
            count_out++;
        }
        q++;
    }

    g_00a2d7cc = poly;
    g_00a2d7e4 = count_out;
}
