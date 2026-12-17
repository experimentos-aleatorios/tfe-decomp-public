#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/* PORT NOTES:
 * Target: PC.EXE VA 0x00467f90..0x0046886f (GAME / TU 28), 2272 byte span.
 * Emits transformed 2D vertices for one source record: decodes up to 20
 * vertex pointers (each xor 0xa5a5a5a5), derives UVs from the record's
 * 8-bit corner coordinates, optionally clips/merges the fan, allocates a
 * cache record, applies alpha/fog and writes 32-byte GPU vertices.  A
 * submit helper follows and emits a two-vertex pair.
 * Calling convention: __fastcall (ecx=obj, edx=n, stack arg at +0x3b0);
 * FPO frame 0x39c, callee-saved ebx/ebp/esi/edi, ret 0x4.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022.
 * g_005e92e8 is the fog palette; the fog byte is its low byte.
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

typedef struct TextureEntry {
    void *texture;
    int unknown;
} TextureEntry;

typedef struct Rec688 {
    int f00;
    int flags;
    int f08;
    int count;
    int f10;
} Rec688;

typedef struct GpuVertex {
    float x;              /* +0x00 */
    float y;              /* +0x04 */
    float f20;            /* +0x08 */
    float f24;            /* +0x0c */
    unsigned char colorB; /* +0x10 */
    unsigned char colorG; /* +0x11 */
    unsigned char colorR; /* +0x12 */
    unsigned char alpha;  /* +0x13 */
    unsigned char pad14[3];
    unsigned char fog;    /* +0x17 */
    float u;              /* +0x18 */
    float v;              /* +0x1c */
} GpuVertex;

typedef struct Vtx {
    float x;              /* +0x00 */
    float y;              /* +0x04 */
    float z;              /* +0x08 */
    unsigned char pad0c[8];
    float f14;            /* +0x14 */
    float u;              /* +0x18 */
    float v;              /* +0x1c */
    unsigned int f20;     /* +0x20 */
} Vtx;

typedef struct Obj467f90 {
    int f00;
    unsigned char r, g, b, flags;
    void *f08;
    union {
        struct { unsigned char c0, c1; unsigned short w0e; } s;
        void *f0c;
    } u0c;
    void *f10;
    unsigned char c14, c15;
    unsigned short w16;
    void *f18;
    unsigned char c1c, c1d;
    void *f20;
    unsigned char c24, c25;
} Obj467f90;

/* Exact [esp+off] layout of t_467f90's long-lived locals; the frame is
 * 0x39c bytes: scratch slots up to +0x13, this block from +0x14, then
 * the vertex fan (+0x3c) and the clip buffer (+0x8c). */
typedef struct Locals467f90 {
    int dim;                       /* +0x18 */
    int base1c;                    /* +0x1c */
    int base20;                    /* +0x20 */
    int sp24;                      /* +0x24 */
    int sp28;                      /* +0x28 */
    int sp2c;                      /* +0x2c */
    int maskOr;                    /* +0x30 */
    float scale;                   /* +0x34 */
    float sp38;                    /* +0x38 */
    Vtx *verts[20];                /* +0x3c .. +0x8b */
    char buf[0x31c];               /* +0x8c .. +0x3a7 */
} Locals467f90;

extern int g_004b5c70;
extern int g_004b5c74;
extern unsigned int g_004b5c80;
extern TextureEntry g_004c6920[];
extern int g_004d0560[];
extern int g_00510560;
extern unsigned int g_0051057c;
extern unsigned int g_00510580;
extern int g_00546ad4;
extern int g_005e8edc;
extern int g_005e9d98;
extern int g_005e9dc8;
extern void *g_005e9dcc;
extern int g_005e92e8[];
extern GpuVertex g_005f1618[];
extern Rec688 g_00671618[];
extern Rec688 g_0068f618[];
extern int g_00694618[];
extern int g_0069e258;
extern int g_0069e25c;
extern int g_0069e260;
extern int g_0069e264;
extern unsigned int g_007bce50;

extern const float g_004aa3c8;  /* 0.0f */
extern const float g_004aa3d8;  /* 10.0f */
extern const float g_004aa3dc;  /* 0.5f */
extern const float g_004aa3e0;  /* 0.04f */
extern const float g_004aa3e4;  /* 1.0f */
extern const float g_004aa3e8;  /* -255.0f */
extern const double g_004aa3f0; /* -0.5 */
extern const float g_004b7cd4;  /* 0.9955f */

extern int __fastcall fn_4620c0(int b, int a, int *px, int *py, int *pz, int arg6);
extern float __fastcall fn_466e30(float x);
extern int __fastcall fn_466e50(Vtx **pts, int npoints);
extern int __fastcall fn_477a70(int index, int param, int x, int y);
extern int __fastcall fn_47a310(int (__fastcall *merge)(Vtx *, Vtx *, int), Vtx **arr, int n,
                               float thr);
extern int __fastcall fn_47b1d0(void *param1, void *param2, Vtx **arr, int count, void *outBuf);
extern int __fastcall fn_47b3b0(void *a1, void *a2, Vtx *a3, Vtx *a4);
extern int __fastcall fn_479eb0(Vtx *a, Vtx *b, int n);
extern int __fastcall fn_47a450(void);
extern int __fastcall fn_47b010(void);

static __inline int avg3(int a, int b, int c) { return (a + b + c) / 3; }

/* UV = (corner - base - (-0.5)) / dim, kept in double until the float store. */
#define UV_FIELD(c, base) \
    ((float)(((double)((int)(unsigned char)(c) - (base)) - g_004aa3f0) / (double)dim))

int __fastcall t_467f90(Obj467f90 *obj, int n, int arg4)
{
    int nBelow;
    int i;
    Rec688 *out;
    Vtx *v;
    unsigned char g, r, b;
    unsigned char alpha;
    int t14;
    int dim;
    int baseY;
    int baseX;
    int tex;
    struct { int flags; int mode; int orMask; } mm;
    float zScale;
    float zOverride;
    Vtx *pts[20];
    char outbuf[0x320];
    Vtx **pp;
    TextureEntry *te;
    float fog;
    int fi;
    int andMask;

    andMask = -1;
    mm.orMask = 0;
    alpha = 0xff;
    dim = 0xff;
    mm.flags = 0;
    zScale = 1.0f;
    mm.mode = 0;

    if (n < 3)
        return 0;

    if (g_005e8edc != 1) {
        if (g_004b5c80 == 0x100u) {
            baseX = obj->u0c.s.c0;
            baseY = obj->u0c.s.c1;
        } else {
            baseX = g_0051057c;
            baseY = g_00510580;
            zScale = 0.001f;
        }
        tex = fn_4620c0(obj->w16, obj->u0c.s.w0e, &baseX, &baseY, &dim,
                        (!(obj->flags & 2)) ? -1 : ((obj->w16 >> 5) & 3));
        if (fn_477a70(obj->w16, obj->u0c.s.w0e, baseX, baseY))
            mm.flags = 0x20;
    } else {
        baseX = avg3(obj->c1c, obj->c14, obj->u0c.s.c0);
        baseY = avg3(obj->c1d, obj->c15, obj->u0c.s.c1);
        {
            int r2 = fn_4620c0(obj->w16, obj->u0c.s.w0e, &baseX, &baseY, &dim,
                              (!(obj->flags & 2)) ? -1 : ((obj->w16 >> 5) & 3));
            baseY = 0;
            baseX = 0;
            tex = r2;
        }
        dim = 0x100;
        {
            int idx = obj->u0c.s.w0e;
            te = (g_004d0560[idx] == -1) ? 0 : &g_004c6920[g_004d0560[idx]];
        }
        if (((int *)te->texture)[1] != 0)
            mm.flags = 0x20;
    }

    pts[0] = (Vtx *)((unsigned int)obj->f08 ^ 0xa5a5a5a5u);
    pts[1] = (Vtx *)((unsigned int)obj->f10 ^ 0xa5a5a5a5u);
    if (n == 3) {
        pts[2] = (Vtx *)((unsigned int)obj->f18 ^ 0xa5a5a5a5u);
    } else {
        pts[3] = (Vtx *)((unsigned int)obj->f18 ^ 0xa5a5a5a5u);
        pts[2] = (Vtx *)((unsigned int)obj->f20 ^ 0xa5a5a5a5u);
    }

    pts[0]->u = UV_FIELD(obj->u0c.s.c0, baseX);
    pts[0]->v = UV_FIELD(obj->u0c.s.c1, baseY);
    pts[1]->u = UV_FIELD(obj->c14, baseX);
    pts[1]->v = UV_FIELD(obj->c15, baseY);
    if (n == 3) {
        pts[2]->u = UV_FIELD(obj->c1c, baseX);
        pts[2]->v = UV_FIELD(obj->c1d, baseY);
    } else {
        pts[2]->u = UV_FIELD(obj->c24, baseX);
        pts[2]->v = UV_FIELD(obj->c25, baseY);
        pts[3]->u = UV_FIELD(obj->c1c, baseX);
        pts[3]->v = UV_FIELD(obj->c1d, baseY);
    }

    t14 = 0;
    if (pts[0]->z == g_004aa3d8) {
        t14 = 1;
        zOverride = fn_466e30((float)arg4);
    }

    nBelow = 0;
    for (i = 0; i < n; i++) {
        if (!(pts[i]->f14 > g_004aa3dc))
            nBelow++;
    }
    if (nBelow == n)
        return 0;
    if (nBelow != 0)
        n = fn_47a310(fn_479eb0, pts, n, 0.5f);

    if (n > 0) {
        Vtx **p = pts;
        int m = n;
        do {
            unsigned int f20 = (*p++)->f20;
            andMask &= f20;
            mm.orMask |= f20;
        } while (--m);
    }

    if (andMask != 0)
        return 0;
    if (mm.orMask != 0) {
        g_007bce50 = (unsigned int)fn_47a450;
        n = fn_47b1d0((void *)g_004b5c70, (void *)g_004b5c74, pts, n, outbuf);
        if (n < 3)
            return 0;
    }

    if (g_00510560 != 0) {
        fn_466e50(pts, n);
        return 0;
    }

    if (((obj->flags & 2) || (mm.flags & 0x20)) && g_005e9dcc != 0) {
        out = &g_0068f618[g_0069e260++];
    } else {
        out = &g_00671618[g_0069e25c++];
    }
    out->f10 = g_0069e258;
    out->flags = mm.flags | 1;
    out->count = n;
    out->f00 = tex;

    if (obj->flags & 2) {
        switch ((obj->w16 >> 5) & 3) {
        case 0:
            out->flags |= 2;
            if (g_005e9d98 == 8 || g_005e9d98 == 0x200)
                alpha = 0x80;
            break;
        case 1:
            mm.mode = 1;
            out->flags |= 4;
            if (g_005e9dc8 == 0) {
                if (g_005e9d98 == 8 || g_005e9d98 == 0x200)
                    alpha = 0x80;
            }
            if (g_005e8edc == 1 && g_005e9dc8 == 0)
                alpha = 0x80;
            break;
        case 2:
            out->flags |= 8;
            if (g_005e8edc == 1)
                alpha = 0x80;
            if (g_005e9dc8 == 0) {
                if (g_005e9d98 == 8 || g_005e9d98 == 0x200)
                    alpha = 0x80;
            }
            break;
        case 3:
            mm.mode = 1;
            out->flags |= 0x10;
            if (g_005e8edc == 1) {
                if (g_005e9dc8 == 0)
                    alpha = 0x40;
                obj->r >>= 1;
                obj->g >>= 1;
                obj->b >>= 1;
            } else if (g_005e9d98 == 8 || g_005e9d98 == 0x200) {
                alpha = 0x80;
            } else {
                r = obj->r >> 1;
                g = obj->g >> 1;
                b = obj->b >> 1;
                obj->r = r;
                obj->g = g;
                obj->b = b;
            }
            break;
        }
    } else if (obj->flags & 1) {
        r = 0xff;
        g = 0xff;
        b = 0xff;
        obj->r = r;
        obj->g = g;
        obj->b = b;
    }

    if (n > 0) {
        tex = n;
        pp = pts;
        do {
            v = *pp;
            { float x = v->x; g_005f1618[g_0069e258].x = x; }
            { float y = v->y; g_005f1618[g_0069e258].y = y; }
            if (t14 != 0)
                g_005f1618[g_0069e258].f24 = zOverride;
            else
                g_005f1618[g_0069e258].f24 = v->z * zScale;
            g_005f1618[g_0069e258].f20 = g_004aa3e4 - g_005f1618[g_0069e258].f24 * g_004aa3e0;
            { float u = v->u; g_005f1618[g_0069e258].u = u; }
            { float w = v->v; g_005f1618[g_0069e258].v = w; }
            g_005f1618[g_0069e258].alpha = alpha;

            if (g_00546ad4 != 0 && mm.mode == 0) {
                fog = (g_005f1618[g_0069e258].f20 - g_004b7cd4) / (g_004aa3e4 - g_004b7cd4);
                if (fog < g_004aa3c8)
                    fog = g_004aa3c8;
                fi = (int)(fog * g_004aa3e8);
                g_005f1618[g_0069e258].fog = *(unsigned char *)&g_005e92e8[-fi];
                r = (unsigned char)obj->r;
                g_005f1618[g_0069e258].colorR = (unsigned char)(((int)r * g_005f1618[g_0069e258].fog) >> 8);
                g = (unsigned char)obj->g;
                g_005f1618[g_0069e258].colorG = (unsigned char)(((int)g * g_005f1618[g_0069e258].fog) >> 8);
                b = (unsigned char)obj->b;
                g_005f1618[g_0069e258].colorB = (unsigned char)(((int)b * g_005f1618[g_0069e258].fog) >> 8);
            } else {
                g_005f1618[g_0069e258].fog = 0xff;
                g_005f1618[g_0069e258].colorR = obj->r;
                g_005f1618[g_0069e258].colorG = obj->g;
                g_005f1618[g_0069e258].colorB = obj->b;
            }

            g_0069e258++;
            pp++;
        } while (--tex);
    }

    return 1;
}

/* Submit helper: queues the two corner vertices of a record as GPU
 * vertices (target 0x468780, 231 bytes). */
int __fastcall fn_468780(Obj467f90 *obj)
{
    Vtx *vp[2];
    int i;

    vp[0] = (Vtx *)((unsigned int)obj->f08 ^ 0xa5a5a5a5u);
    vp[1] = (Vtx *)((unsigned int)obj->u0c.f0c ^ 0xa5a5a5a5u);

    g_007bce50 = (unsigned int)fn_47b010;
    if (fn_47b3b0((void *)g_004b5c70, (void *)g_004b5c74, vp[0], vp[1]) == 0)
        return 1;

    g_00694618[g_0069e264++] = g_0069e258;
    for (i = 0; i < 2; i++) {
        Vtx *v = vp[i];
        { float fx = v->x; g_005f1618[g_0069e258].x = fx; }
        { float fy = v->y; g_005f1618[g_0069e258].y = fy; }
        g_005f1618[g_0069e258].f24 = 1.0f;
        g_005f1618[g_0069e258].f20 = 0.0f;
        g_005f1618[g_0069e258].u = 0.0f;
        g_005f1618[g_0069e258].v = 0.0f;
        g_005f1618[g_0069e258].colorR = obj->r;
        g_005f1618[g_0069e258].colorG = obj->g;
        g_005f1618[g_0069e258].colorB = obj->b;
        g_005f1618[g_0069e258].alpha = 0xff;
        g_005f1618[g_0069e258].fog = 0xff;
        g_0069e258++;
    }

    return 1;
}
