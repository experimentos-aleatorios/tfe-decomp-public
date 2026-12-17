/*
 * src/g28/t_466fc0.c -- Clean C reconstruction of the 0x00466fc0 span
 * (flat-shaded t_466fc0 + Gouraud-shaded t_467360).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466fc0..0x0046799f (TU 28); two consecutive span
 *   functions packed in one object: flat-shaded t_466fc0 and Gouraud-shaded
 *   t_467360.  Both decode XOR-obfuscated vertex pointers into a 20-entry
 *   clipping buffer, merge/count/clip through fn_47a310 / fn_47b1d0, apply
 *   fog, and emit 32-byte vertex blocks into g_005f1618.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - /Gy must be disabled so both functions stay in one .text section (packed span).
 * * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

#include <windows.h>

typedef struct Vert {
    float x;
    float y;
    float z;
    int pad0c[2];
    float alpha;
    float u;
    float v;
    int clipFlags;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char pad27;
} Vert;

typedef struct Blk32 {
    float x;
    float y;
    float fogValue;
    float zScale;
    unsigned char b;
    unsigned char g;
    unsigned char r;
    unsigned char a;
    unsigned char pad14[3];
    unsigned char fog;
    unsigned char pad18[8];
} Blk32;

typedef struct Rec {
    int id;
    int flags;
    int pad08;
    int blk;
    int arg;
} Rec;

typedef struct Poly1 {
    int pad00;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char flags;
    unsigned int v0;
    unsigned int v1;
    unsigned int v2;
    unsigned int v3;
} Poly1;

typedef struct Poly2 {
    int pad00;
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char flags;
    unsigned int v0;
    unsigned char r1;
    unsigned char g1;
    unsigned char b1;
    unsigned char pad0f;
    unsigned int v1;
    unsigned char r2;
    unsigned char g2;
    unsigned char b2;
    unsigned char pad17;
    unsigned int v2;
    unsigned char r3;
    unsigned char g3;
    unsigned char b3;
    unsigned char pad1f;
    unsigned int v3;
} Poly2;

/* Exact stack image of the Gouraud entry point (locals start at [esp+0x10]). */
typedef struct GouraudLocals {
    unsigned char pad10[3];
    unsigned char alpha;      /* 0x13 */
    int work;                 /* 0x14: or-mask, reused as final loop counter */
    int andMask;              /* 0x18 */
    int useZOverride;         /* 0x1c */
    float zOverride;          /* 0x20 */
    Vert *verts[20];          /* 0x24 */
    char clipBuf[0x320];      /* 0x74 */
} GouraudLocals;

extern const float g_004aa3c8;
extern const float g_004aa3d8;
extern const float g_004aa3dc;
extern const float g_004aa3e4;
extern const float g_004aa3e8;
extern const float g_004b7cd4;
extern int g_005e92e8[256];
extern int g_004b5c70;
extern int g_004b5c74;
extern int g_00510560;
extern int g_00546ad4;
extern int g_005e9dcc;
extern Blk32 g_005f1618[];
extern Rec g_00671618[];
extern Rec g_0068f618[];
extern int g_0069e258;
extern int g_0069e25c;
extern int g_0069e260;
extern void (*g_007bce50)(void);

extern float __fastcall fn_466e30(float x);
extern int __fastcall fn_466e50(Vert **verts, int count);
extern void fn_47a100(void);
extern void fn_479c50(void);
extern int __fastcall fn_47a310(void (*cb)(void), Vert **verts, int count, float plane);
extern void fn_47b010(void);
extern int __fastcall fn_47b1d0(int a1, int a2, Vert **verts, int count, void *clipBuf);

int __fastcall t_466fc0(Poly1 *poly, int count, int arg3)
{
    unsigned char fg;
    unsigned char fb;
    int useZOverride;
    unsigned char fr;
    float zOverride;
    Vert *verts[20];
    char clipBuf[0x320];
    int andMask;
    int orMask;
    int i;
    Rec *rec;

    andMask = -1;
    orMask = 0;
    if (count < 3)
        return 0;

    verts[0] = (Vert *)(poly->v0 ^ 0xa5a5a5a5u);
    verts[1] = (Vert *)(poly->v1 ^ 0xa5a5a5a5u);
    if (count == 3)
        verts[2] = (Vert *)(poly->v2 ^ 0xa5a5a5a5u);
    else {
        verts[3] = (Vert *)(poly->v2 ^ 0xa5a5a5a5u);
        verts[2] = (Vert *)(poly->v3 ^ 0xa5a5a5a5u);
    }

    useZOverride = 0;
    if (verts[0]->z == g_004aa3d8) {
        useZOverride = 1;
        zOverride = fn_466e30((float)arg3);
    }

    {
        int behindCount = 0;
        for (i = 0; i < count; i++) {
            if (verts[i]->alpha <= g_004aa3dc)
                behindCount++;
        }
        if (behindCount == count)
            return 0;
        if (behindCount != 0)
            count = fn_47a310(fn_47a100, verts, count, 0.5f);
    }

    for (i = 0; i < count; i++) {
        int fl = verts[i]->clipFlags;
        andMask &= fl;
        orMask |= fl;
    }
    if (andMask != 0)
        return 0;

    if (orMask != 0) {
        if (count > 0) {
            Vert **pp = verts;
            int n = count;
            do {
                Vert *vp = *pp++;
                float u = vp->u, z = vp->z;
                vp->u = (float)((double)z * (double)u);
                vp->v = (float)((double)vp->v * (double)vp->z);
            } while (--n);
        }
        g_007bce50 = fn_47b010;
        count = fn_47b1d0(g_004b5c70, g_004b5c74, verts, count, clipBuf);
        if (count < 3)
            return 0;
        for (i = 0; i < count; i++) {
            Vert *vp = verts[i];
            vp->u /= vp->z;
            vp->v /= vp->z;
        }
    }

    if (g_00510560 != 0) {
        fn_466e50(verts, count);
        return 0;
    }

    if ((poly->flags & 2) && g_005e9dcc != 0)
        rec = &g_0068f618[g_0069e260++];
    else
        rec = &g_00671618[g_0069e25c++];
    rec->arg = g_0069e258;
    rec->blk = count;
    rec->flags = 0;
    rec->id = 0;

    fr = (unsigned char)(poly->r >> 1);
    fg = (unsigned char)(poly->g >> 1);
    fb = (unsigned char)(poly->b >> 1);

    for (i = 0; i < count; i++) {
        Vert *vp = verts[i];
        int idx = g_0069e258;
        float x, y, z;
        float val;

        x = vp->x;
        g_005f1618[idx].x = x;
        y = vp->y;
        g_005f1618[idx].y = y;
        if (useZOverride)
            g_005f1618[idx].zScale = zOverride;
        else {
            z = vp->z;
            g_005f1618[idx].zScale = z;
        }
        val = g_004aa3e4 - g_005f1618[idx].zScale * 0.04f;
        g_005f1618[idx].fogValue = val;
        if (g_00546ad4 != 0) {
            float t = (val - g_004b7cd4) / (g_004aa3e4 - g_004b7cd4);
            int fi;
            if (t < g_004aa3c8)
                t = g_004aa3c8;
            fi = (int)(t * g_004aa3e8);
            g_005f1618[idx].fog = ((unsigned char *)g_005e92e8)[-fi * 4];
            g_005f1618[idx].r = (unsigned char)((fr * g_005f1618[idx].fog) >> 8);
            g_005f1618[idx].g = (unsigned char)((fg * g_005f1618[idx].fog) >> 8);
            g_005f1618[idx].b = (unsigned char)((fb * g_005f1618[idx].fog) >> 8);
        } else {
            g_005f1618[idx].fog = 0xff;
            g_005f1618[idx].r = fr;
            g_005f1618[idx].g = fg;
            g_005f1618[idx].b = fb;
        }
        g_005f1618[idx].a = 0xff;
        g_0069e258 = idx + 1;
    }
    return 1;
}

int __fastcall t_467360(Poly2 *poly, int count, int arg3)
{
    GouraudLocals l;
    Vert *s;
    Vert **p;
    Rec *rec;
    int hitCount;
    int n;
    unsigned char r, g, b;
    float z;
    float val;

    l.andMask = -1;
    l.work = 0;
    if (count < 3)
        return 0;

    l.verts[0] = (Vert *)(poly->v0 ^ 0xa5a5a5a5u);
    l.verts[1] = (Vert *)(poly->v1 ^ 0xa5a5a5a5u);
    if (count == 3) {
        l.verts[2] = (Vert *)(poly->v2 ^ 0xa5a5a5a5u);
    } else {
        l.verts[3] = (Vert *)(poly->v2 ^ 0xa5a5a5a5u);
        l.verts[2] = (Vert *)(poly->v3 ^ 0xa5a5a5a5u);
    }

    b = poly->b0;
    g = poly->g0;
    r = poly->r0;
    s = l.verts[0];
    s->r = r;
    s->g = g;
    s->b = b;
    b = poly->b1;
    g = poly->g1;
    r = poly->r1;
    s = l.verts[1];
    s->r = r;
    s->g = g;
    s->b = b;

    if (count == 3) {
        unsigned char t16 = poly->b2, t15 = poly->g2;
        s = l.verts[2];
        s->r = poly->r2;
        l.useZOverride = 0;
        s->g = t15;
        s->b = t16;
    } else {
        {
            unsigned char t1c = poly->r3, t1e = poly->b3;
            g = poly->g3;
            s = l.verts[2];
            s->r = t1c;
            s->g = g;
            s->b = t1e;
        }
        {
            unsigned char t16 = poly->b2, t15 = poly->g2;
            s = l.verts[3];
            s->r = poly->r2;
            l.useZOverride = 0;
            s->g = t15;
            s->b = t16;
        }
    }
    if (l.verts[0]->z == g_004aa3d8) {
        l.useZOverride = 1;
        l.zOverride = fn_466e30((float)arg3);
    }

    hitCount = 0;
    if (count > 0) {
        p = l.verts;
        n = count;
        do {
            if (!((*p)->alpha > g_004aa3dc))
                hitCount++;
            p++;
        } while (--n);
    }
    if (hitCount == count)
        return 0;
    if (hitCount != 0)
        count = fn_47a310(fn_479c50, l.verts, count, 0.5f);

    if (count > 0) {
        p = l.verts;
        n = count;
        do {
            int fl = (*p)->clipFlags;
            l.andMask &= fl;
            l.work |= fl;
            p++;
        } while (--n);
    }
    if (l.andMask != 0)
        return 0;

    if (l.work != 0) {
        if (count > 0) {
            p = l.verts;
            n = count;
            do {
                s = *p;
                {
                    float z = s->z, u = s->u;
                    s->u = (float)((double)z * (double)u);
                    s->v = (float)((double)s->v * (double)s->z);
                }
                p++;
            } while (--n);
        }
        g_007bce50 = fn_47b010;
        count = fn_47b1d0(g_004b5c70, g_004b5c74, l.verts, count, l.clipBuf);
        if (count < 3)
            return 0;
        if (count > 0) {
            p = l.verts;
            n = count;
            do {
                s = *p;
                s->u /= s->z;
                s->v /= s->z;
                p++;
            } while (--n);
        }
    }

    if (g_00510560 != 0) {
        fn_466e50(l.verts, count);
        return 0;
    }

    if ((poly->flags & 2) && g_005e9dcc != 0)
        rec = &g_0068f618[g_0069e260++];
    else
        rec = &g_00671618[g_0069e25c++];
    rec->arg = g_0069e258;
    rec->blk = count;
    rec->flags = 0x40;
    rec->id = 0;
    if (poly->flags & 2)
        rec->flags |= 2;
    if (rec->flags & 2) l.alpha = 0x80; else l.alpha = 0xff;

    if (count > 0) {
        p = l.verts;
        l.work = count;
        do {
            int idx = g_0069e258;
            s = *p;
            z = s->x;
            g_005f1618[idx].x = z;
            z = s->y;
            g_005f1618[idx].y = z;
            if (l.useZOverride)
                g_005f1618[idx].zScale = l.zOverride;
            else {
                float t = s->z;
                g_005f1618[idx].zScale = t;
            }
            val = g_004aa3e4 - g_005f1618[idx].zScale * 0.04f;
            g_005f1618[idx].fogValue = val;
            if (g_00546ad4 != 0) {
                float t = (val - g_004b7cd4) / (g_004aa3e4 - g_004b7cd4);
                if (t < g_004aa3c8)
                    t = g_004aa3c8;
                g_005f1618[idx].fog =
                    (unsigned char)g_005e92e8[-(int)(t * g_004aa3e8)];
                g_005f1618[idx].r =
                    (unsigned char)((s->r * g_005f1618[idx].fog) >> 8);
                g_005f1618[idx].g =
                    (unsigned char)((s->g * g_005f1618[idx].fog) >> 8);
                g_005f1618[idx].b =
                    (unsigned char)((s->b * g_005f1618[idx].fog) >> 8);
            } else {
                g_005f1618[idx].fog = 0xff;
                g_005f1618[idx].r = s->r;
                g_005f1618[idx].g = s->g;
                g_005f1618[idx].b = s->b;
            }
            g_005f1618[idx].a = l.alpha;
            g_0069e258++;
            p++;
        } while (--l.work);
    }
    return 1;
}
