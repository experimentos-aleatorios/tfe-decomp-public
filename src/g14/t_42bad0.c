/*
 * src/g14/t_42bad0.c -- Clean C reconstruction of 0x0042bad0 (1,648 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042bad0..0x0042c140 (TU 14, GAME, 442 insns, 60 relocs).
 * - Semantics: Weather/particle quad emitter. Early-outs unless pad bits 0x1e0
 *   are active; selects up to two particle model objects (objA, objB) from
 *   pad bits 0x80/0x40/0x20, computes the billboard rotation matrix m1 via
 *   fn_458650, caches quad vertex pointers and UV templates from both models,
 *   and walks the 256-entry particle table g_00a2e0c0[256]. For each active
 *   entry (animIdx != -1, skipping odd entries under bit 0x80), transforms the
 *   world offset into m2 via fn_459280/fn_458810, projects the quad into
 *   POLY_FT4 buffer g_00a2d7cc via fn_459020 (capped at 0x310 packets in
 *   g_00a2d7e4), clamps depth to [0..0x7ff], applies far (> 0xbea) or near
 *   (< 0x2bc) depth-cue fog blending into g_00546b78 using g_00546bcc..bce,
 *   assigns variant-shifted or base UVs, and submits each packet to OT
 *   g_00a2d814 via fn_454d20.
 * - Headers: Includes <windows.h>, <ddraw.h>, and <d3d.h> (the game's standard
 *   DirectDraw/Direct3D headers), placing local symbol IDs in the original
 *   TU-14 Pass-2 HASH16 bucket.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 1,648/1,648 B, 0 differing bytes, 60/60 relocs, 0 /W3 warnings,
 *   lawcheck --strict-code CLEAN, make rebuild 10/10 PASS.
 */
#include <windows.h>
#include <ddraw.h>

typedef union Color4 {
    unsigned int d;
    struct {
        unsigned char r, g, b, a;
    } c;
} Color4;

typedef struct SVector {
    short x, y, z, w;
} SVector;

typedef struct MATRIX {
    short m[9];
    short pad;
    int t[3];
} MATRIX;

typedef struct Model {
    Color4 color;
    int uv0;
    int uv1;
    unsigned short u2;
    unsigned char i0e;
    unsigned char i0f;
    unsigned short u3;
    unsigned char i12;
    unsigned char i13;
} Model;

typedef struct Node {
    char pad0[8];
    SVector *verts;
    char pad0c[0xc];
    Model *model;
} Node;

typedef struct ObjSub {
    char pad0[0x38];
    Node *node;
} ObjSub;

typedef struct Obj {
    char pad0[4];
    ObjSub *f04;
} Obj;

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[6];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;

typedef struct POLY_FT4 {
    unsigned int tag;
    Color4 color;
    short x0, y0;
    int uv0;
    short x1, y1;
    int uv1;
    short x2, y2;
    unsigned short u2;
    short pad1e;
    short x3, y3;
    unsigned short u3;
    short pad26;
} POLY_FT4;

typedef struct ColorRamp {
    Color4 head;
    short sr, sg, sb;
    unsigned char pad[2];
    int ir, ig, ib;
} ColorRamp;

typedef struct PartRec {
    short animIdx;
    short y1;
    short y2;
    short variant;
    short dx;
    short dy;
    short dz;
    short pad;
} PartRec;

extern unsigned int *g_004b5c58;
extern POLY_FT4 *g_00a2d7cc;
extern int g_00a2d7e4;
extern int *g_00a2d814;
extern AnimInfo *g_00a2fa00;
extern Obj *g_00a319d4, *g_00a319d8, *g_00a319dc, *g_00a319e0;
extern short g_00a5c66a;
extern short g_00a2e0c6;
extern PartRec g_00a2e0c0[256];
extern char g_00a5c680[];
extern ColorRamp g_00546b78;
extern short g_00546b94;
extern int g_00546bcc;
extern unsigned char g_00546bcd;
extern unsigned char g_00546bce;

extern void __fastcall fn_454d20(int *a, POLY_FT4 *b);
extern void __fastcall fn_4585e0(void *p);
extern void __fastcall fn_458630(void *p);
extern short *__fastcall fn_458650(const short *angles, short *out);
extern void *__fastcall fn_458810(void *m0, MATRIX *m1, MATRIX *m2);
extern int __fastcall fn_459020(SVector *a, SVector *b, SVector *c, SVector *d,
                                SVector *o1, SVector *o2, SVector *o3, SVector *o4,
                                int *unused, int *outFlag);
extern int __fastcall fn_459280(SVector *in, int *out, int *out2);

#include <d3d.h>

void __fastcall t_42bad0(void)
{
    MATRIX m1, m2;
    SVector sv;
    SVector rot;
    Color4 color;
    int local;
    POLY_FT4 *out;
    Obj *objA = 0, *objB = 0;
    Node *na, *nb;
    Model *m, *n;
    SVector *av, *bv;
    SVector *v0ea, *v0fa, *v12a, *v13a, *v0eb, *v0fb, *v12b, *v13b;
    int m_uv0, m_uv1, n_uv0, n_uv1;
    unsigned short m_u2, m_u3, n_u2, n_u3;
    int i, dist, scaled, idx;
    short rotFlag;

    out = g_00a2d7cc;
    if ((*g_004b5c58 & 0x1e0u) == 0)
        return;

    if (*g_004b5c58 & 0x80u) {
        objA = g_00a319d4;
        objB = objA;
    }
    if (*g_004b5c58 & 0x40u) {
        objA = g_00a319d8;
        objB = objA;
    }
    if (*g_004b5c58 & 0x20u) {
        objA = g_00a319dc;
        objB = g_00a319e0;
    }

    rot.x = 0;
    rot.z = 0xc00;
    rot.y = (short)(0x400 - g_00a5c66a);
    if ((*g_004b5c58 & 0x20u) && (*g_004b5c58 & 0x100u))
        rot.x = 0;
    else
        rot.x = 0x38;
    if (*g_004b5c58 & 0x80u)
        rot.x = (short)((rot.x + (g_00a2e0c6 >> 2)) & 0xfff);
    fn_458650((const short *)&rot, (short *)&m1);

    if (objA != 0 && objB != 0) {
        na = objA->f04->node;
        m = na->model;
        nb = objB->f04->node;
        n = nb->model;
        if (m != 0 && n != 0) {
            av = na->verts;
            v0ea = av + m->i0e;
            v0fa = av + m->i0f;
            v12a = av + m->i12;
            v13a = av + m->i13;
            bv = nb->verts;
            v0eb = bv + m->i0e;
            v0fb = bv + m->i0f;
            v12b = bv + m->i12;
            v13b = bv + m->i13;
            m_uv0 = m->uv0;
            m_uv1 = m->uv1;
            m_u2 = m->u2;
            m_u3 = m->u3;
            n_uv0 = n->uv0;
            n_uv1 = n->uv1;
            n_u2 = n->u2;
            n_u3 = n->u3;

            for (i = 0; i < 256; i++) {
                idx = g_00a2e0c0[i].animIdx;
                if (idx == -1)
                    continue;
                if ((*g_004b5c58 & 0x80u) && (i & 1))
                    continue;

                fn_4585e0(g_00a5c680);
                fn_458630(g_00a5c680);

                sv.x = (short)(g_00a2fa00[idx].fieldA + g_00a2e0c0[i].dx);
                sv.z = (short)(g_00a2e0c0[i].dz + g_00a2fa00[idx].fieldC);
                sv.y = (short)(-(g_00a2e0c0[i].y2 + g_00a2e0c0[i].y1 + g_00a2e0c0[i].dy));

                fn_459280(&sv, &m2.t[0], &local);
                fn_458810(g_00a5c680, &m1, &m2);
                fn_4585e0(&m2);
                fn_458630(&m2);

                if ((*g_004b5c58 & 0x20u) && g_00a2e0c0[i].variant != 0) {
                    rotFlag = 1;
                    color = n->color;
                    dist = fn_459020(v0eb, v0fb, v13b, v12b,
                                     (SVector *)&out->x0, (SVector *)&out->x1,
                                     (SVector *)&out->x2, (SVector *)&out->x3,
                                     &local, &local);
                } else {
                    rotFlag = 0;
                    color = m->color;
                    dist = fn_459020(v0ea, v0fa, v13a, v12a,
                                     (SVector *)&out->x0, (SVector *)&out->x1,
                                     (SVector *)&out->x2, (SVector *)&out->x3,
                                     &local, &local);
                }

                if (g_00a2d7e4 == 0x310)
                    break;

                if (dist < 0)
                    dist = 0;
                if (dist > 0x7ff)
                    dist = 0x7ff;

                scaled = dist << 2;
                if (scaled > 0xbea) {
                    short t = (short)((scaled - 0xbea) * 4);
                    int cr, cg, cb;

                    g_00546b94 = t;
                    g_00546b78.head = color;

                    cr = (color.c.r * (0x1000 - t) + (g_00546bcc & 0xff) * t) >> 12;
                    cg = (color.c.g * (0x1000 - t) + g_00546bcd * t) >> 12;
                    cb = (color.c.b * (0x1000 - t) + g_00546bce * t) >> 12;
                    if (cr > 0xff) cr = 0xff; else if (cr < 0) cr = 0;
                    if (cg > 0xff) cg = 0xff; else if (cg < 0) cg = 0;
                    if (cb > 0xff) cb = 0xff; else if (cb < 0) cb = 0;

                    g_00546b78.head.c.r = (unsigned char)cr;
                    g_00546b78.head.c.g = (unsigned char)cg;
                    g_00546b78.sr = g_00546b78.head.c.r;
                    g_00546b78.ir = g_00546b78.sr;
                    g_00546b78.head.c.b = (unsigned char)cb;
                    g_00546b78.sg = g_00546b78.head.c.g;
                    g_00546b78.ig = g_00546b78.sg;
                    g_00546b78.sb = g_00546b78.head.c.b;
                    g_00546b78.ib = g_00546b78.sb;

                    out->color = g_00546b78.head;
                    out->color.c.a = m->color.c.a;
                } else if (scaled < 0x2bc) {
                    short t = (short)((0x2bc - scaled) << 4);
                    int cr, cg, cb;

                    g_00546b78.head = color;
                    g_00546b94 = t;

                    cr = (color.c.r * (0x1000 - t) + (g_00546bcc & 0xff) * t) >> 12;
                    cg = (color.c.g * (0x1000 - t) + g_00546bcd * t) >> 12;
                    cb = (color.c.b * (0x1000 - t) + g_00546bce * t) >> 12;
                    if (cr > 0xff) cr = 0xff; else if (cr < 0) cr = 0;
                    if (cg > 0xff) cg = 0xff; else if (cg < 0) cg = 0;
                    if (cb > 0xff) cb = 0xff; else if (cb < 0) cb = 0;

                    g_00546b78.head.c.r = (unsigned char)cr;
                    g_00546b78.head.c.g = (unsigned char)cg;
                    g_00546b78.sr = g_00546b78.head.c.r;
                    g_00546b78.ir = g_00546b78.sr;
                    g_00546b78.head.c.b = (unsigned char)cb;
                    g_00546b78.sg = g_00546b78.head.c.g;
                    g_00546b78.ig = g_00546b78.sg;
                    g_00546b78.sb = g_00546b78.head.c.b;
                    g_00546b78.ib = g_00546b78.sb;

                    out->color = g_00546b78.head;
                    out->color.c.a = m->color.c.a;
                } else {
                    out->color = color;
                }

                if (rotFlag != 0) {
                    unsigned int t = 4 - g_00a2e0c0[i].variant;
                    t = ((t & 2) << 7) + (t & 1);
                    t <<= 4;
                    out->uv0 = t + n_uv0;
                    out->uv1 = t + n_uv1;
                    out->u2 = (unsigned short)(t + n_u2);
                    out->u3 = (unsigned short)(t + n_u3);
                } else {
                    out->uv0 = m_uv0;
                    out->uv1 = m_uv1;
                    out->u2 = m_u2;
                    out->u3 = m_u3;
                }

                fn_454d20(&g_00a2d814[dist], out);
                out++;
                g_00a2d7e4++;
            }
        }
    }
    g_00a2d7cc = out;
}
