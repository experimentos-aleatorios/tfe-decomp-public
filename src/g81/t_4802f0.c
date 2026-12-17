/*
 * src/g81/t_4802f0.c -- Clean A+ C reconstruction of 0x004802f0 (1,184 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004802f0..0x00480790 (TU 81/82 auto-merged 2-row span, 1178 B code / 1184 B span).
 * - __fastcall(SPRT *sprt<ecx>, int arg2<edx>, int h, int w), ret 0x8.
 * - Scales SPRT x/y and builds a 4-vertex quad in the g_00546c50 / g_005d9410 vertex pool
 *   (first 3 vertices inlined with pool-end bounds check against &g_00546c50[15000] == 0x005d9410;
 *   4th vertex appended via fn_468d10), then submits via fn_47fbb0(&quad, 4, arg2).
 * - RECOVERED_RDATA: 4 B float literal 0.0f matching PC.EXE 0x004aa608..0x004aa60c.
 * - BREAKTHROUGH: Reloading `v = g_005d9410` before each field store causes MSVC 5.0 /O2 to emit
 *   exact 5-byte `mov eax, ds:0x5d9410` reloads and integer-register float copies without any casts.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stdlib.h>
#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SPRT {
    u32 tag;
    u8 r0, g0, b0, code;
    short x0, y0;
    u8 u0, v0;
    u16 clut;
} SPRT;

typedef struct QuadPrim {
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
} QuadPrim;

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
extern VVert g_00546c50[];
extern VVert *g_005d9410;

extern int __cdecl fn_45b2b0(int a1, const char *a2);
extern u32 __fastcall fn_468d10(void *pool, float x, float y, float z, float f0c, float f10, float f14);
extern void __fastcall fn_47fbb0(QuadPrim *q, int nverts, int arg2);

int __fastcall t_4802f0(SPRT *sprt, int arg2, int h, int w)
{
    QuadPrim quad;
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
    quad.clut = sprt->clut;
    h--;
    w--;
    quad.tpage = g_004c68cc;
    quad.code = (u8)((quad.code & 0xfd) | 1);

    sprt->x0 = (short)(int)((float)sprt->x0 * g_004b5c8c);
    sprt->y0 = (short)(int)((float)sprt->y0 * g_004b5c90);
    sw = (int)((float)h * g_004b5c8c);
    sh = (int)((float)w * g_004b5c90);

    /* vertex 1 */
    fy = (float)sprt->y0;
    fx = (float)sprt->x0;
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
        if (vx < 0.0f) cx = 1;
        else if (vx > (float)mx) cx = 2;
        else cx = 0;
        if (vy < 0.0f) cy = 4;
        else if (vy > (float)my) cy = 8;
        else cy = 0;
    }
    v->clip = cy | cx;
    v = g_005d9410++;
    quad.v0 = (u32)v ^ 0xa5a5a5a5u;
    quad.u0 = sprt->u0;
    quad.uv0 = sprt->v0;

    /* vertex 2 */
    fy = (float)sprt->y0;
    sw = (short)sw;
    fx = (float)(sprt->x0 + sw);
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
        if (vx < 0.0f) cx = 1;
        else if (vx > (float)mx) cx = 2;
        else cx = 0;
        if (vy < 0.0f) cy = 4;
        else if (vy > (float)my) cy = 8;
        else cy = 0;
    }
    v->clip = cy | cx;
    v = g_005d9410++;
    quad.v1 = (u32)v ^ 0xa5a5a5a5u;
    quad.u1 = (u8)((u8)h + sprt->u0);
    quad.uv1 = (u8)sprt->v0;

    /* vertex 3 */
    sh = (short)sh;
    {
        float fy = (float)(sprt->y0 + sh);
        fx = (float)sprt->x0;
        if (g_005d9410 >= &g_00546c50[15000]) {
            fn_45b2b0(0, g_004b5cf8);
        }
        v = g_005d9410; v->x = fx;
        v = g_005d9410; v->y = fy;
    }
    v = g_005d9410; v->f0c = 0.0f;
    v = g_005d9410; v->f10 = 0.0f;
    v = g_005d9410; v->f14 = 1.5f;
    v = g_005d9410; v->z = 1.0f;
    {
        int my = g_004b5c74, mx = g_004b5c70;
        float vy, vx;
        v = g_005d9410;
        vy = v->y;
        vx = v->x;
        if (vx < 0.0f) cx = 1;
        else if (vx > (float)mx) cx = 2;
        else cx = 0;
        if (vy < 0.0f) cy = 4;
        else if (vy > (float)my) cy = 8;
        else cy = 0;
    }
    v->clip = cy | cx;
    v = g_005d9410++;
    quad.v2 = (u32)v ^ 0xa5a5a5a5u;
    quad.u2 = sprt->u0;
    quad.uv2 = (u8)(sprt->v0 + (u8)w);

    /* vertex 4 via fn_468d10 */
    quad.v3 = fn_468d10(g_00546c50,
                        (float)(sprt->x0 + sw),
                        (float)(sprt->y0 + sh),
                        1.0f, 0.0f, 0.0f, 1.5f);
    quad.u3 = (u8)(sprt->u0 + (u8)h);
    quad.uv3 = (u8)(sprt->v0 + (u8)w);

    fn_47fbb0(&quad, 4, arg2);
    return 1;
}
