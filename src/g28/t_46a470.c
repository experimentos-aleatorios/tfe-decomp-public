/*
 * src/g28/t_46a470.c -- Clean C reconstruction of 2-function TU 0x0046a470..0x0046aa50 (TU 28, GAME).
 *
 * PORT NOTES:
 * - Targets:
 *   1) t_46a470: PC.EXE VA 0x0046a470..0x0046a93e (1230 B code / 1232 B span, 51 relocs).
 *      __fastcall(ecx=obj, edx=n), one stack arg (a value reinterpreted as int/float),
 *      ret 0x4, FPO frame 0x68. Pipeline: decode XOR'd vertex pointers -> alpha reject ->
 *      base coords + scale -> fn_477ae0 focal setup -> per-vertex UV projection -> optional
 *      merge -> texture/code lookup -> render-record selection -> per-vertex buffer emit.
 *   2) t_46a940: PC.EXE VA 0x0046a940..0x0046aa50 (262 B code / 272 B span, 19 relocs).
 *      D3D/Libsys3D 2-vertex line primitive emitter — decodes two XOR-masked vertex pointers,
 *      writes RGB color, appends 2 Rec entries into g_006b2c10 (applying -0.5f offset to
 *      second endpoint, w=22.0f, packed color via fn_47bc20), records start index.
 * - Shared .rdata pool: 0x004aa41c..0x004aa42c (16 B: 1.0f, 0.002f, 0.001f, -0.5f) emitted
 *   natively by MSVC 5.0 and shared across both functions (eliminates extern g_004aa428).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>

typedef struct Obj46 {
    unsigned char pad00[4];
    unsigned char b04, b05, b06, flags07;
    unsigned int dw08;
    unsigned char b0c, b0d;
    unsigned short w0e;
    unsigned int dw10;
    unsigned char b14, b15;
    unsigned short w16;
    unsigned int dw18;
    unsigned char b1c, b1d;
    unsigned char pad1e[2];
    unsigned int dw20;
    unsigned char b24, b25;
} Obj46;

typedef union IF { int i; float f; } IF;

typedef struct Vtx46 {
    float f00, f04;
    IF u08;
    unsigned char pad0c[8];
    float f14, f18, f1c;
} Vtx46;

typedef struct Rec46 {
    int f00, f04, f08, f0c, f10, f14, f18;
} Rec46;

typedef struct Buf46 {
    float f00;
    float f04;
    int   pad08;
    float f0c;
    int   color;
    int   pad14;
    float f18;
    float f1c;
} Buf46;

extern int g_004b7e6c, g_004b7e68, g_004b7e64, g_004b7e7c;
extern unsigned int g_004b5c80, g_0051057c, g_00510580;
extern unsigned char g_00479eb0[];
extern const float g_004aa414, g_004aa418;
extern float g_004b7d30, g_0069e280, g_0069e284;
extern Buf46 g_006b2c10[];
extern unsigned char g_0073ec10[], g_0075ac10[], g_0077ec10[];
extern int g_0079eda4, g_0079eda8, g_0079edac;
typedef struct Glob79 { int i0, i1; } Glob79;
extern Glob79 g_0079eda0;

extern float __stdcall fn_469ad0(float x);
extern int __fastcall fn_477a70(int index, int param, int x, int y);
extern int __fastcall fn_477ae0(int slot, int key, int *out_x, int *out_y, int *out_z, int mode);
extern int __fastcall fn_47a310(void *merge, Vtx46 **arr, int n, float thr);
extern int __fastcall fn_47bc20(unsigned char r, unsigned char g, unsigned char b, unsigned char a);

#define MAGIC 0xa5a5a5a5u

int __fastcall t_46a470(Obj46 *obj, int n, IF arg)
{
    float scale;
    int baseY, baseX, tmp, outZ, ret24, color;
    Vtx46 *ptrs[20];
    int i, count, tex, alpha, k;
    Vtx46 *v;
    Vtx46 **p;
    Rec46 *rec;
    float inv;

    scale = 1.0f;
    if (g_004b7e6c == 0 && n == 3) goto ret0;
    if (g_004b7e68 == 0 && n == 4) goto ret0;
    if (g_004b7e64 == 0) return 0;

    ptrs[0] = (Vtx46 *)(obj->dw08 ^ MAGIC);
    ptrs[1] = (Vtx46 *)(obj->dw10 ^ MAGIC);
    if (n == 3) {
        ptrs[2] = (Vtx46 *)(obj->dw18 ^ MAGIC);
    } else {
        ptrs[3] = (Vtx46 *)(obj->dw18 ^ MAGIC);
        ptrs[2] = (Vtx46 *)(obj->dw20 ^ MAGIC);
    }

    count = 0;
    for (i = 0; i < n; i++)
        if (!(ptrs[i]->f14 > g_004aa414))
            count++;
    if (count == n) goto ret0;

    if (g_004b5c80 == 0x100u) {
        baseX = obj->b0c;
        baseY = obj->b0d;
    } else {
        baseX = g_0051057c;
        baseY = g_00510580;
        if (obj->flags07 & 2) {
            scale = 0.002f;
            if (!(obj->w16 & 0x20)) scale = 0.001f;
        } else {
            scale = 0.001f;
        }
    }

    if (!(obj->flags07 & 2)) tmp = -1;
    else tmp = (obj->w16 >> 5) & 3;
    ret24 = fn_477ae0(obj->w16, obj->w0e, &baseX, &baseY, &outZ, tmp);

    inv = 1.0f / (float)outZ;
    tmp = obj->b0c - baseX;
    ptrs[0]->f18 = ((float)tmp - (-0.5f)) * inv;
    tmp = obj->b0d - baseY;
    ptrs[0]->f1c = ((float)tmp - (-0.5f)) * inv;
    tmp = obj->b14 - baseX;
    ptrs[1]->f18 = ((float)tmp - (-0.5f)) * inv;
    tmp = obj->b15 - baseY;
    ptrs[1]->f1c = ((float)tmp - (-0.5f)) * inv;
    if (n == 3) {
        { float u = (float)(obj->b1c - baseX); ptrs[2]->f18 = (u - (-0.5f)) * inv; }
        { float u = (float)(obj->b1d - baseY); ptrs[2]->f1c = (u - (-0.5f)) * inv; }
    } else {
        { float u = (float)(obj->b24 - baseX); ptrs[2]->f18 = (u - (-0.5f)) * inv; }
        { float u = (float)(obj->b25 - baseY); ptrs[2]->f1c = (u - (-0.5f)) * inv; }
        { float u = (float)(obj->b1c - baseX); ptrs[3]->f18 = (u - (-0.5f)) * inv; }
        { float u = (float)(obj->b1d - baseY); ptrs[3]->f1c = (u - (-0.5f)) * inv; }
    }

    if (count) n = fn_47a310(g_00479eb0, ptrs, n, 0.5f);

    tmp = 0;
    if (ptrs[0]->u08.f == g_004aa418) {
        tmp = 1;
        arg.f = fn_469ad0((float)arg.i);
    }

    tex = fn_477a70(obj->w16, obj->w0e, baseX, baseY);

    if (obj->flags07 & 1) color = fn_47bc20(0xff, 0xff, 0xff, 0);
    else color = fn_47bc20(obj->b04, obj->b05, obj->b06, 0);

    if ((obj->flags07 & 2) && ((obj->w16 & 0x60) == 0x40)) {
        alpha = -1;
        scale *= g_004b7d30;
        rec = (Rec46 *)(g_0075ac10 + g_0079eda8 * 28);
        g_0079eda8++;
    } else if (tex) {
        rec = (Rec46 *)(g_0077ec10 + (g_0079eda0.i1 * 8 - g_0079eda4) * 4);
        scale *= g_0069e284;
        if ((obj->flags07 & 2) && (obj->w16 & 0x20)) {
            color = (color & 0xff) << 1;
            alpha = color;
            if ((unsigned)alpha > 0xff) alpha = 0xff;
            color = fn_47bc20(0xff, 0xff, 0xff, 0);
            g_0079eda4++;
        } else {
            alpha = -1;
            g_0079eda4++;
        }
    } else {
        alpha = arg.i;
        scale *= g_0069e280;
        rec = (Rec46 *)(g_0073ec10 + g_0079eda0.i0 * 28);
        g_0079eda0.i0++;
    }

    rec->f18 = g_0079edac;
    rec->f00 = ret24;
    rec->f14 = n;
    rec->f04 = g_004b7e7c;
    rec->f08 = tex;
    rec->f0c = alpha;

    if (n > 0) {
        p = ptrs;
        for (k = n; k > 0; k--) {
            if (tmp) (*p)->u08.i = arg.i;
            v = *p++;
            tex = g_0079edac;
            { float x = v->f00; g_006b2c10[tex].f00 = x; }
            { float y = v->f04; g_006b2c10[tex].f04 = y; }
            g_006b2c10[tex].f0c = v->u08.f * scale;
            { float a = v->f18; g_006b2c10[tex].f18 = a; }
            { float b = v->f1c; g_006b2c10[tex].f1c = b; }
            g_0079edac++;
            g_006b2c10[tex].color = color;
        }
    }
    return 1;
ret0:
    return 0;
}

extern int g_0079ad90[];
extern int g_0079edb0;

extern int __fastcall fn_47bc20(unsigned char r, unsigned char g, unsigned char b, unsigned char a);

typedef struct LineVtx46 {
    float x;
    float y;
    unsigned char pad[0x1c];
    unsigned char f24;
    unsigned char f25;
    unsigned char f26;
} LineVtx46;

typedef struct LineRec46 {
    float x;
    float y;
    int pad0;
    float w;
    int v;
    int pad1;
    int a;
    int b;
} LineRec46;

typedef struct LineInput46 {
    unsigned char pad0[4];
    unsigned char f4;
    unsigned char f5;
    unsigned char f6;
    unsigned char pad1;
    int f8;
    int fc;
} LineInput46;

int __fastcall t_46a940(LineInput46 *p)
{
    int arr[2] = { p->f8 ^ 0xa5a5a5a5, p->fc ^ 0xa5a5a5a5 };
    int *q;
    int n;
    int i;
    unsigned char e;
    unsigned char d;
    unsigned char c;
    LineVtx46 *o;
    int cur;
    float fx;
    float fy;

    d = p->f4;
    e = p->f5;
    c = p->f6;

    q = arr;
    n = 2;
    do {
        o = (LineVtx46 *)*q++;
        o->f25 = e;
        o->f24 = d;
        o->f26 = c;
        n--;
    } while (n != 0);

    cur = g_0079edac;
    g_0079ad90[g_0079edb0] = cur;
    g_0079edb0++;

    for (i = 0; i < 2; i++) {
        fx = ((LineVtx46 *)arr[i])->x;
        ((LineRec46 *)g_006b2c10)[g_0079edac].x = fx;
        fy = ((LineVtx46 *)arr[i])->y;
        ((LineRec46 *)g_006b2c10)[g_0079edac].y = fy;
        if (i == 1) {
            ((LineRec46 *)g_006b2c10)[g_0079edac].x -= (-0.5f);
            ((LineRec46 *)g_006b2c10)[g_0079edac].y -= (-0.5f);
        }
        ((LineRec46 *)g_006b2c10)[g_0079edac].w = 22.0f;
        ((LineRec46 *)g_006b2c10)[g_0079edac].a = 0;
        ((LineRec46 *)g_006b2c10)[g_0079edac].b = 0;
        ((LineRec46 *)g_006b2c10)[g_0079edac].v = fn_47bc20(((LineVtx46 *)arr[i])->f24, ((LineVtx46 *)arr[i])->f25, ((LineVtx46 *)arr[i])->f26, 0);
        g_0079edac++;
    }
    return 1;
}
