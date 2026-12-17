/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00468870..0x00468d0f (GAME / TU 28), 1184 B span.
 * __fastcall(Obj68870 *obj<ecx>, int arg2<edx>, int h, int w), ret 0x8.
 * Scales obj->x0/y0, emits a 4-vertex quad into the g_00546c50 / g_005d9410
 * vertex pool (first 3 vertices inlined with pool-end bounds check against
 * &g_00546c50[15000]; 4th appended via fn_468d10), then submits via
 * fn_467f90(&quad, 4, arg2). Same shape as verified sibling src/g81/t_4802f0.c.
 */
#include <stdlib.h>
#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Obj68870 {
    u8 pad00[8];
    short x0;       /* +0x08 */
    short y0;       /* +0x0a */
    u8 u0;          /* +0x0c */
    u8 v0;          /* +0x0d */
    u16 clut;       /* +0x0e */
} Obj68870;

typedef struct QuadPrim28 {
    u32 tag;
    u8 r0, g0, b0, code;
    u32 v0;
    u8 u0, uv0;
    u16 clut;
    u32 v1;
    u8 u1, uv1;
    u16 tpage;
    u32 v2;
    u8 u2, uv2;
    u16 pad1;
    u32 v3;
    u8 u3, uv3;
    u16 pad2;
} QuadPrim28;

typedef struct VVert {
    float x;
    float y;
    float z;
    float f0c;
    float f10;
    float f14;
    int f18;
    int f1c;
    int clip;
    int f24;
} VVert;

extern int g_004b5c70;
extern int g_004b5c74;
extern float g_004b5c8c;
extern float g_004b5c90;
extern const char g_004b5cf8[];
extern u16 g_004c68cc;
extern const float g_004aa3c8;
extern VVert g_00546c50[];
extern VVert *g_005d9410;

extern int __cdecl fn_45b2b0(int a1, const char *a2);
extern unsigned int __fastcall fn_468d10(void *pool, float f1, float f2,
                                         float f3, float f4, float f5,
                                         float f6);
extern void __fastcall fn_467f90(QuadPrim28 *q, int nverts, int arg2);

int __fastcall t_468870(Obj68870 *obj, int arg2, int h, int w)
{
    QuadPrim28 quad;
    int sw;
    int sh;
    float fx;
    float fy;
    VVert *v;
    int cx;
    int cy;
    int mx;
    int my;

    quad.r0 = 0x80;
    quad.g0 = 0x80;
    quad.b0 = 0x80;
    quad.clut = obj->clut;
    h--;
    w--;
    quad.tpage = g_004c68cc;
    quad.code = (u8)((quad.code & 0xfd) | 1);

    obj->x0 = (short)(int)((float)obj->x0 * g_004b5c8c);
    obj->y0 = (short)(int)((float)obj->y0 * g_004b5c90);
    sw = (int)((float)h * g_004b5c8c);
    sh = (int)((float)w * g_004b5c90);

    /* vertex 1 */
    fy = (float)obj->y0;
    fx = (float)obj->x0;
    if (g_005d9410 >= &g_00546c50[15000]) {
        fn_45b2b0(0, g_004b5cf8);
    }
    v = g_005d9410; v->x = fx;
    v = g_005d9410; v->y = fy;
    v = g_005d9410; v->f0c = 0.0f;
    v = g_005d9410; v->f10 = 0.0f;
    v = g_005d9410; v->f14 = 1.5f;
    v = g_005d9410; v->z = 1.0f;
    v = g_005d9410;
    my = g_004b5c74;
    mx = g_004b5c70;
    {
        float vy = v->y;
        float vx = v->x;
        if (vx < g_004aa3c8) cx = 1;
        else if (vx > (float)mx) cx = 2;
        else cx = 0;
        if (vy < g_004aa3c8) cy = 4;
        else if (vy > (float)my) cy = 8;
        else cy = 0;
    }
    v->clip = cy | cx;
    v = g_005d9410++;
    quad.v0 = (u32)v ^ 0xa5a5a5a5u;
    quad.u0 = obj->u0;
    quad.uv0 = obj->v0;

    /* vertex 2 */
    fy = (float)obj->y0;
    sw = (short)sw;
    fx = (float)(obj->x0 + sw);
    if (g_005d9410 >= &g_00546c50[15000]) {
        fn_45b2b0(0, g_004b5cf8);
    }
    v = g_005d9410; v->x = fx;
    v = g_005d9410; v->y = fy;
    v = g_005d9410; v->f0c = 0.0f;
    v = g_005d9410; v->f10 = 0.0f;
    v = g_005d9410; v->f14 = 1.5f;
    v = g_005d9410; v->z = 1.0f;
    v = g_005d9410;
    my = g_004b5c74;
    mx = g_004b5c70;
    {
        float vy = v->y;
        float vx = v->x;
        if (vx < g_004aa3c8) cx = 1;
        else if (vx > (float)mx) cx = 2;
        else cx = 0;
        if (vy < g_004aa3c8) cy = 4;
        else if (vy > (float)my) cy = 8;
        else cy = 0;
    }
    v->clip = cy | cx;
    v = g_005d9410++;
    quad.v1 = (u32)v ^ 0xa5a5a5a5u;
    quad.u1 = (u8)((u8)h + obj->u0);
    quad.uv1 = obj->v0;

    /* vertex 3 */
    sh = (short)sh;
    {
        float fy3 = (float)(obj->y0 + sh);
        fx = (float)obj->x0;
        if (g_005d9410 >= &g_00546c50[15000]) {
            fn_45b2b0(0, g_004b5cf8);
        }
        v = g_005d9410; v->x = fx;
        v = g_005d9410; v->y = fy3;
    }
    v = g_005d9410; v->f0c = 0.0f;
    v = g_005d9410; v->f10 = 0.0f;
    v = g_005d9410; v->f14 = 1.5f;
    v = g_005d9410; v->z = 1.0f;
    {
        int my3 = g_004b5c74, mx3 = g_004b5c70;
        float vy, vx;
        v = g_005d9410;
        vy = v->y;
        vx = v->x;
        if (vx < g_004aa3c8) cx = 1;
        else if (vx > (float)mx3) cx = 2;
        else cx = 0;
        if (vy < g_004aa3c8) cy = 4;
        else if (vy > (float)my3) cy = 8;
        else cy = 0;
    }
    v->clip = cy | cx;
    v = g_005d9410++;
    quad.v2 = (u32)v ^ 0xa5a5a5a5u;
    quad.u2 = obj->u0;
    quad.uv2 = (u8)(obj->v0 + (u8)w);

    /* vertex 4 via fn_468d10 */
    quad.v3 = fn_468d10(g_00546c50,
                        (float)(obj->x0 + sw),
                        (float)(obj->y0 + sh),
                        1.0f, 0.0f, 0.0f, 1.5f);
    quad.u3 = (u8)(obj->u0 + (u8)h);
    quad.uv3 = (u8)(obj->v0 + (u8)w);

    fn_467f90(&quad, 4, arg2);
    return 1;
}
