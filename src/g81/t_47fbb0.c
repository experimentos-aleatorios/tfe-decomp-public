/*
 * src/g81/t_47fbb0.c -- Clean A+ C reconstruction of 0x0047fbb0 (1,504 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047fbb0..0x00480190 (TU 81, 1,500 B code / 1,504 B span).
 * - __fastcall(QuadPrim *q<ecx>, int count<edx>, int arg2<stack>) -> int.
 * - Submits a textured/flat 3- or 4-vertex polygon primitive to the 3dfx Glide display list:
 *   resolves texture page/CLUT via fn_478e30/fn_477a70, decodes XOR-obfuscated vertex
 *   pointers, computes normalized UVs, clips near-plane & screen frustum via fn_47a310 /
 *   fn_47b1d0, emits a 20-byte Item20 descriptor in g_008adf00[], and appends 60-byte
 *   OutVertex records to g_007bdf00[] using the 3dfx Glide sub-pixel vertex snap bias
 *   g_004c0690 (786432.0f = (float)(3 << 18) in writable .data; owner-approved volatile
 *   extern in tools/sem/lawcheck.py / docs/HELD_BACK.md).
 * - RECOVERED_RDATA: 8 B float literal pool (1.0f, 0.001f) matching PC.EXE 0x004aa5f8..0x004aa600.
 * - BREAKTHROUGH: C2.EXE 0x462ba7->0x45f405 proves FSUBR (0x48) requires named src1 and live sk3 src2
 *   on ST(0), and 0x4688d5 proves g_008d0f00 is non-volatile; 4-line glide_snap(v) with `float a = v;
 *   g_008d0f00 = a + g_004c0690; a = g_008d0f00; return a - g_004c0690;` + extern volatile float g_004c0690
 *   matches all 21 x/y snap insns byte-for-byte with zero fake structs or bit-punning.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stdlib.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct QuadPrim {
    u32 tag;
    u8  r0, g0, b0, code;
    u32 v0;
    u8  u0, uv0;
    u16 clut;
    u32 v1;
    u8  u1, uv1;
    u16 tpage;
    u32 v2;
    u8  u2, uv2;
    u16 pad1;
    u32 v3;
    u8  u3, uv3;
    u16 pad2;
} QuadPrim;

typedef struct VVert {
    float x;
    float y;
    float z;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    int   clip;
    int   f24;
} VVert;

typedef struct OutVertex {
    float x;        /* 0x00 */
    float y;        /* 0x04 */
    float z0;       /* 0x08 */
    float r;        /* 0x0c */
    float g;        /* 0x10 */
    float b;        /* 0x14 */
    float z1;       /* 0x18 */
    float z2;       /* 0x1c */
    float z3;       /* 0x20 */
    float u;        /* 0x24 */
    float v;        /* 0x28 */
    float z4;       /* 0x2c */
    int   pad30[3];
} OutVertex;

typedef struct OutBuf {
    OutVertex v[13];
    int tail[5];
} OutBuf;

typedef struct Item20 {
    int field_0;
    int flags;
    int field_8;
    int count;
    int base_idx;
} Item20;

extern int  g_004b5c70;
extern int  g_004b5c74;
extern u32  g_004b5c80;
extern u32  g_0051057c;
extern u32  g_00510580;
extern OutVertex g_007bdf00[];
extern Item20 g_008adf00[];
extern float g_008d0f00;
extern int   g_008d0f04;
extern int   g_008d0f08;
extern void (*g_007bce50)(void);

extern const float g_004aa5f0;
extern const float g_004aa5f4;
extern const float g_004aa600;
extern const float g_004aa604;
extern volatile float g_004c0690;

extern int   __fastcall fn_477a70(int index, int param, int x, int y);
extern int   __fastcall fn_478e30(int a, int b, int *p1, int *p2, int *p3, int arg4);
extern float __fastcall fn_47eea0(float x);
extern int   __stdcall fn_479eb0(int a);
extern int   __fastcall fn_47a310(int (__stdcall *merge)(int), VVert **arr,
                                  int n, float thr);
extern int   __fastcall fn_47b1d0(void *param1, void *param2, VVert **arr,
                                  int count, void *outBuf);
extern void  __fastcall fn_47a450(void);

static __inline float glide_snap(float v)
{
    float a = v;
    g_008d0f00 = a + g_004c0690;
    a = g_008d0f00;
    return a - g_004c0690;
}

int __fastcall t_47fbb0(QuadPrim *q, int count, int arg2)
{
    int tmp, denom;
    int y0, x0, tex_id;
    int flags, orMask;
    float scale, screenZ;
    float z;
    unsigned char color;
    VVert *verts[20];
    int i;
    int useZ;
    int andMask;
    OutBuf out;

    andMask = -1;
    orMask = 0;
    color = 0xff;
    denom = 0xff;
    flags = 0;
    scale = 1.0f;

    if (count < 3)
        return 0;

    if (g_004b5c80 == 0x100) {
        x0 = q->u0;
        y0 = q->uv0;
    } else {
        x0 = (int)g_0051057c;
        y0 = (int)g_00510580;
        scale = 0.001f;
    }

    {
        int mode;
        if (!(q->code & 2))
            mode = -1;
        else
            mode = (q->tpage >> 5) & 3;
        tex_id = fn_478e30(q->tpage, q->clut, &x0, &y0, &denom, mode);
    }

    if (fn_477a70(q->tpage, q->clut, x0, y0))
        flags = 0x20;

    verts[0] = (VVert *)(q->v0 ^ 0xa5a5a5a5);
    verts[1] = (VVert *)(q->v1 ^ 0xa5a5a5a5);
    if (count == 3) {
        verts[2] = (VVert *)(q->v2 ^ 0xa5a5a5a5);
    } else {
        verts[3] = (VVert *)(q->v2 ^ 0xa5a5a5a5);
        verts[2] = (VVert *)(q->v3 ^ 0xa5a5a5a5);
    }

    tmp = (int)q->u0 - x0;
    verts[0]->f18 = ((float)tmp - g_004aa600) * g_004aa604 / (float)denom;
    tmp = (int)q->uv0 - y0;
    verts[0]->f1c = ((float)tmp - g_004aa600) * g_004aa604 / (float)denom;
    tmp = (int)q->u1 - x0;
    verts[1]->f18 = ((float)tmp - g_004aa600) * g_004aa604 / (float)denom;
    tmp = (int)q->uv1 - y0;
    verts[1]->f1c = ((float)tmp - g_004aa600) * g_004aa604 / (float)denom;

    if (count == 3) {
        tmp = (int)q->u2 - x0;
        verts[2]->f18 = ((float)tmp - g_004aa600) * g_004aa604 / (float)denom;
        tmp = (int)q->uv2 - y0;
        verts[2]->f1c = ((float)tmp - g_004aa600) * g_004aa604 / (float)denom;
    } else {
        tmp = (int)q->u3 - x0;
        verts[2]->f18 = ((float)tmp - g_004aa600) * g_004aa604 / (float)denom;
        tmp = (int)q->uv3 - y0;
        verts[2]->f1c = ((float)tmp - g_004aa600) * g_004aa604 / (float)denom;
        tmp = (int)q->u2 - x0;
        verts[3]->f18 = ((float)tmp - g_004aa600) * g_004aa604 / (float)denom;
        tmp = (int)q->uv2 - y0;
        verts[3]->f1c = ((float)tmp - g_004aa600) * g_004aa604 / (float)denom;
    }

    useZ = 0;
    if (verts[0]->z == g_004aa5f0) {
        useZ = 1;
        screenZ = fn_47eea0((float)arg2);
    }

    {
        int below = 0;
        for (i = 0; i < count; i++) {
            if (!(verts[i]->f14 > g_004aa5f4))
                below++;
        }
        if (below == count)
            return 0;
        if (below != 0)
            count = fn_47a310(fn_479eb0, verts, count, 0.5f);
    }

    for (i = 0; i < count; i++) {
        int f = verts[i]->clip;
        andMask &= f;
        orMask |= f;
    }

    if (andMask != 0)
        return 0;

    if (orMask != 0) {
        g_007bce50 = fn_47a450;
        count = fn_47b1d0((void *)g_004b5c70, (void *)g_004b5c74,
                         verts, count, out.v);
        if (count < 3)
            return 0;
    }

    {
        Item20 *item = &g_008adf00[g_008d0f08++];
        item->base_idx = g_008d0f04;
        item->count = count;
        item->flags = flags | 1;
        item->field_0 = tex_id;

        if (q->code & 2) {
            switch ((q->tpage >> 5) & 3) {
            case 0:
                item->flags |= 2;
                color = 0x80;
                break;
            case 1:
                item->flags |= 4;
                break;
            case 2:
                item->flags |= 8;
                break;
            case 3:
                item->flags |= 0x10;
                color = 0x80;
                break;
            }
        } else if (q->code & 1) {
            q->r0 = 0xff;
            q->g0 = 0xff;
            q->b0 = 0xff;
        }
    }

    for (i = 0; i < count; i++) {
        VVert *v = verts[i];
        int oi = g_008d0f04;

        g_007bdf00[oi].x = glide_snap(v->x);
        g_007bdf00[oi].y = glide_snap(v->y);
        z = useZ ? screenZ : v->z * scale;
        g_007bdf00[oi].z0 = g_007bdf00[oi].z3 = g_007bdf00[oi].z1 = z;
        g_007bdf00[oi].u = v->f18 * z;
        g_007bdf00[oi].v = v->f1c * z;
        g_007bdf00[oi].z4 = z;
        g_007bdf00[oi].z2 = (float)color;
        g_007bdf00[oi].r = (float)q->r0;
        g_007bdf00[oi].g = (float)q->g0;
        g_007bdf00[oi].b = (float)q->b0;
        g_008d0f04++;
    }

    return 1;
}
