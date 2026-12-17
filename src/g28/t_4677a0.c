#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x004677a0..0x00467f90 (TU 28, GAME), MSVC 5.0 SP3 /Gr /O2.
 * Decodes 3 or 4 polygon vertices of a command record, projects their texture
 * coordinates, merges/clips them and appends render blocks at g_005f1618.
 * Returns 1 when blocks were emitted, 0 on every reject/early-out path.
 */

typedef unsigned char u8;  /* 8-bit */
typedef unsigned short u16;

/* 0xc-byte vertex record embedded in the command. */
typedef struct Vertex4677a0 {
    u8 r;               /* +0x00 */
    u8 g;               /* +0x01 */
    u8 b;               /* +0x02 */
    u8 flags;           /* +0x03 */
    int pos;            /* +0x04 */
    u8 x;               /* +0x08 */
    u8 y;               /* +0x09 */
    u16 index;          /* +0x0a */
} Vertex4677a0;

typedef struct Cmd4677a0 {
    int field00;            /* +0x00 */
    Vertex4677a0 v[4];      /* +0x04 */
} Cmd4677a0;

/* Decoded vertex reached through the XOR-obfuscated position pointers. */
typedef struct Slot4677a0 {
    float x;                /* +0x00 */
    float y;                /* +0x04 */
    float z;                /* +0x08 */
    int pad0c[2];           /* +0x0c */
    float f14;              /* +0x14 */
    float u;                /* +0x18 */
    float v;                /* +0x1c */
    int f20;                /* +0x20 */
    u8 r;                   /* +0x24 */
    u8 g;                   /* +0x25 */
    u8 b;                   /* +0x26 */
    u8 pad27;               /* +0x27 */
} Slot4677a0;

/* Scratch record handed to the renderer (0x14 bytes). */
typedef struct Out4677a0 {
    int f00;                /* +0x00 */
    int f04;                /* +0x04 */
    int f08;                /* +0x08 */
    int count;              /* +0x0c */
    int f10;                /* +0x10 */
} Out4677a0;

/* 0x20-byte render block appended to g_005f1618. */
typedef struct Blk4677a0 {
    float x;                /* +0x00 */
    float y;                /* +0x04 */
    float z;                /* +0x08 */
    float depth;            /* +0x0c */
    u8 b;                   /* +0x10 */
    u8 g;                   /* +0x11 */
    u8 r;                   /* +0x12 */
    u8 b13;                 /* +0x13 */
    u8 pad14[3];            /* +0x14 */
    u8 alpha;               /* +0x17 */
    float u;                /* +0x18 */
    float v;                /* +0x1c */
} Blk4677a0;

typedef struct Texture4677a0 {
    int pad0;
    int f04;
} Texture4677a0;

typedef struct TexEntry4677a0 {
    Texture4677a0 *texture;
    int unknown;
} TexEntry4677a0;

typedef int (__stdcall *MergeFn4677a0)(int);

extern int g_004b5c70;
extern int g_004b5c74;
extern unsigned int g_004b5c80;
extern TexEntry4677a0 g_004c6920[];
extern int g_004d0560[];
extern int g_00510560;
extern unsigned int g_0051057c;
extern unsigned int g_00510580;
extern int g_00546ad4;
extern int g_005e8edc;
extern int g_005e92e8[256];
extern int g_005e9d98;
extern int g_005e9dc8;
extern void *g_005e9dcc;
extern Blk4677a0 g_005f1618[];
extern Out4677a0 g_00671618[];
extern Out4677a0 g_0068f618[];
extern int g_0069e258;
extern int g_0069e25c;
extern int g_0069e260;
extern MergeFn4677a0 g_007bce50;

extern const float g_004aa3c8;
extern const float g_004aa3d8;
extern const float g_004aa3dc;
extern const float g_004aa3e0;
extern const float g_004aa3e4;
extern const float g_004aa3e8;
extern const double g_004aa3f0;
extern const float g_004b7cd4;

extern int __fastcall fn_4620c0(int b, int a, int *px, int *py, int *pz,
                                int arg6);
extern float __fastcall fn_466e30(float x);
extern int __fastcall fn_466e50(Slot4677a0 **pts, int npoints);
extern int __fastcall fn_477a70(int index, int param, int x, int y);
extern int __fastcall fn_47a310(MergeFn4677a0 merge, Slot4677a0 **arr,
                                int n, float thr);
extern int __fastcall fn_47b1d0(void *param1, void *param2, Slot4677a0 **arr,
                                int count, Out4677a0 *outBuf);
extern int __stdcall fn_479c50(int x);
extern int __stdcall fn_47a8e0(int x);

int __fastcall t_4677a0(Cmd4677a0 *cmd, int count, int stackArg)
{
    int nBelow;
    int i;
    Out4677a0 *out;
    Slot4677a0 *v;
    u8 g, r, b;
    u8 alpha;
    int t14;
    int dim;
    int baseY;
    int baseX;
    int tex;
    int flags;
    int orMask;
    int andMask;
    int mode;
    float zScale;
    float zOverride;
    Slot4677a0 *pts[20];
    Out4677a0 outbuf[40];
    int d;
    TexEntry4677a0 *te;

    andMask = -1;
    orMask = 0;
    alpha = 0xff;
    dim = 0xff;
    flags = 0;
    zScale = 1.0f;
    mode = 0;

    if (count < 3)
        return 0;

    if (g_005e8edc != 1) {
        if (g_004b5c80 == 0x100) {
            baseX = cmd->v[0].x;
            baseY = cmd->v[0].y;
        } else {
            baseX = g_0051057c;
            baseY = g_00510580;
            zScale = 0.001f;
        }
        d = !(cmd->v[0].flags & 2) ? -1 : ((cmd->v[1].index >> 5) & 3);
        tex = fn_4620c0(cmd->v[1].index, cmd->v[0].index,
                        &baseX, &baseY, &dim, d);
        if (fn_477a70(cmd->v[1].index, cmd->v[0].index, baseX, baseY) != 0)
            flags = 0x20;
    } else {
        baseX = (int)((unsigned int)cmd->v[2].x + cmd->v[0].x + cmd->v[1].x) / 3;
        baseY = (int)((unsigned int)cmd->v[2].y + cmd->v[0].y + cmd->v[1].y) / 3;
        d = !(cmd->v[0].flags & 2) ? -1 : ((cmd->v[1].index >> 5) & 3);
        tex = fn_4620c0(cmd->v[1].index, cmd->v[0].index,
                        &baseX, &baseY, &dim, d);
        baseY = 0;
        baseX = 0;
        dim = 0x100;
        {
            int idx = cmd->v[0].index;
            te = (g_004d0560[idx] == -1) ? 0 : &g_004c6920[g_004d0560[idx]];
        }
        if (te->texture->f04 != 0)
            flags = 0x20;
    }

    pts[0] = (Slot4677a0 *)(cmd->v[0].pos ^ 0xa5a5a5a5u);
    pts[1] = (Slot4677a0 *)(cmd->v[1].pos ^ 0xa5a5a5a5u);
    if (count == 3) {
        pts[2] = (Slot4677a0 *)(cmd->v[2].pos ^ 0xa5a5a5a5u);
    } else {
        pts[3] = (Slot4677a0 *)(cmd->v[2].pos ^ 0xa5a5a5a5u);
        pts[2] = (Slot4677a0 *)(cmd->v[3].pos ^ 0xa5a5a5a5u);
    }

    b = cmd->v[0].b;
    g = cmd->v[0].g;
    r = cmd->v[0].r;
    v = pts[0];
    v->r = r;
    v->g = g;
    v->b = b;
    b = cmd->v[1].b;
    g = cmd->v[1].g;
    r = cmd->v[1].r;
    v = pts[1];
    v->r = r;
    v->g = g;
    v->b = b;
    if (count == 3) {
        b = cmd->v[2].b;
        g = cmd->v[2].g;
        r = cmd->v[2].r;
        v = pts[2];
        v->r = r;
        v->g = g;
        v->b = b;
    } else {
        {
            u8 tb = cmd->v[3].b, tg = cmd->v[3].g;
            v = pts[2];
            v->r = cmd->v[3].r;
            v->g = tg;
            v->b = tb;
        }
        {
            u8 tb = cmd->v[2].b, tg = cmd->v[2].g;
            v = pts[3];
            v->r = cmd->v[2].r;
            v->g = tg;
            v->b = tb;
        }
    }

    t14 = cmd->v[0].x - baseX;
    pts[0]->u = (t14 - g_004aa3f0) / dim;
    t14 = cmd->v[0].y - baseY;
    pts[0]->v = (t14 - g_004aa3f0) / dim;
    t14 = cmd->v[1].x - baseX;
    pts[1]->u = (t14 - g_004aa3f0) / dim;
    t14 = cmd->v[1].y - baseY;
    pts[1]->v = (t14 - g_004aa3f0) / dim;
    if (count == 3) {
        t14 = cmd->v[2].x - baseX;
        pts[2]->u = (t14 - g_004aa3f0) / dim;
        t14 = cmd->v[2].y - baseY;
        pts[2]->v = (t14 - g_004aa3f0) / dim;
    } else {
        t14 = cmd->v[3].x - baseX;
        pts[2]->u = (t14 - g_004aa3f0) / dim;
        t14 = cmd->v[3].y - baseY;
        pts[2]->v = (t14 - g_004aa3f0) / dim;
        t14 = cmd->v[2].x - baseX;
        pts[3]->u = (t14 - g_004aa3f0) / dim;
        t14 = cmd->v[2].y - baseY;
        pts[3]->v = (t14 - g_004aa3f0) / dim;
    }

    t14 = 0;
    if (pts[0]->z == g_004aa3d8) {
        t14 = 1;
        zOverride = fn_466e30((float)stackArg);
    }

    nBelow = 0;
    if (count > 0) {
        Slot4677a0 **p = pts;
        int n = count;
        do {
            if (!((*p)->f14 > g_004aa3dc))
                nBelow++;
            p++;
        } while (--n);
    }
    if (nBelow == count)
        return 0;
    if (nBelow != 0)
        count = fn_47a310(fn_479c50, pts, count, 0.5f);

    if (count > 0) {
        Slot4677a0 **p = pts;
        int n = count;
        do {
            int f = (*p)->f20;
            andMask &= f;
            orMask |= f;
            p++;
        } while (--n);
    }
    if (andMask != 0)
        return 0;

    if (orMask != 0) {
        g_007bce50 = fn_47a8e0;
        count = fn_47b1d0(g_004b5c70, g_004b5c74, pts, count, outbuf);
        if (count < 3)
            return 0;
    }

    if (g_00510560 != 0) {
        fn_466e50(pts, count);
        return 0;
    }

    if (((cmd->v[0].flags & 2) || (flags & 0x20)) && g_005e9dcc != 0) {
        out = &g_0068f618[g_0069e260++];
    } else {
        out = &g_00671618[g_0069e25c++];
    }
    out->f10 = g_0069e258;
    out->f04 = flags | 0x41;
    out->count = count;
    out->f00 = tex;

    if (cmd->v[0].flags & 2) {
        switch ((cmd->v[1].index >> 5) & 3) {
        case 0:
            out->f04 |= 2;
            if (g_005e9d98 == 8 || g_005e9d98 == 0x200)
                alpha = 0x80;
            break;
        case 1:
            mode = 1;
            out->f04 |= 4;
            if (g_005e8edc == 1 && g_005e9dc8 == 0)
                alpha = 0x80;
            break;
        case 2:
            out->f04 |= 8;
            if (g_005e8edc == 1)
                alpha = 0x80;
            break;
        case 3:
            mode = 1;
            out->f04 |= 0x10;
            if (g_005e8edc == 1) {
                if (g_005e9dc8 == 0)
                    alpha = 0x40;
            } else if (g_005e9d98 == 8 || g_005e9d98 == 0x200) {
                alpha = 0x80;
            }
            break;
        }
    }

    if (count > 0) {
        Slot4677a0 **p = pts;
        int n = count;
        do {
            float f;
            v = *p;
            f = v->x;
            g_005f1618[g_0069e258].x = f;
            f = v->y;
            g_005f1618[g_0069e258].y = f;
            if (t14 != 0)
                g_005f1618[g_0069e258].depth = zOverride;
            else
                g_005f1618[g_0069e258].depth = v->z * zScale;
            g_005f1618[g_0069e258].z =
                g_004aa3e4 - g_005f1618[g_0069e258].depth * g_004aa3e0;
            f = v->u;
            g_005f1618[g_0069e258].u = f;
            f = v->v;
            g_005f1618[g_0069e258].v = f;
            g_005f1618[g_0069e258].b13 = alpha;
            if (g_00546ad4 != 0 && mode == 0) {
                float fog = (g_005f1618[g_0069e258].z - g_004b7cd4) /
                            (g_004aa3e4 - g_004b7cd4);
                int fi;
                if (fog < g_004aa3c8)
                    fog = g_004aa3c8;
                fi = (int)(fog * g_004aa3e8);
                g_005f1618[g_0069e258].alpha = ((u8 *)g_005e92e8)[-fi * 4];
                g_005f1618[g_0069e258].r =
                    (u8)((v->r * g_005f1618[g_0069e258].alpha) >> 8);
                g_005f1618[g_0069e258].g =
                    (u8)((v->g * g_005f1618[g_0069e258].alpha) >> 8);
                g_005f1618[g_0069e258].b =
                    (u8)((v->b * g_005f1618[g_0069e258].alpha) >> 8);
            } else {
                g_005f1618[g_0069e258].alpha = 0xff;
                g_005f1618[g_0069e258].r = v->r;
                g_005f1618[g_0069e258].g = v->g;
                g_005f1618[g_0069e258].b = v->b;
            }
            g_0069e258++;
            p++;
        } while (--n);
    }

    return 1;
}
