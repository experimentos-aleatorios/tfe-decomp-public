/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00483600..0x00483ac0 (TU 83), 1213 B code / 1216 B span.
 * - __fastcall(SPRT *sprt<ecx>, int arg2<edx>, int h, int w), ret 0x8.
 * - Scales SPRT x0/y0 by 2.0, then emits a 4-vertex QuadPrim into the
 *   g_00546c50 / g_005d9410 vertex pool. Vertices 1-3 are inlined with the
 *   pool-end bounds check against &g_00546c50[15000] == 0x005d9410 (the
 *   "Trop de points" guard); vertex 4 is appended through fn_468d10.
 *   Finally the quad is submitted with fn_482bf0(&quad, 4, arg2).
 * - y positions are offset by -1.0 for the top edge and +1.0 for the bottom
 *   edge (fsub of the .rdata constant g_004aa648 == -1.0f), and the texture
 *   v coordinates follow the same +-1 expansion.
 * - Same pool / QuadPrim idiom as verified sibling src/g81/t_4802f0.c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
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
extern float g_004aa640;
extern float g_004aa648;
extern float g_004b5c8c;
extern float g_004b5c90;
extern const char g_004b5cf8[];
extern u16 g_004c68cc;
extern VVert g_00546c50[];
extern VVert *g_005d9410;

extern int __cdecl fn_45b2b0(int a1, const char *a2);
extern u32 __fastcall fn_468d10(void *pool, float x, float y, float z,
                                float f0c, float f10, float f14);
extern void __fastcall fn_482bf0(QuadPrim *q, int nverts, int arg2);

int __fastcall t_483600(SPRT *sprt, int arg2, int h, int w)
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

    h--;
    w--;
    quad.r0 = sprt->r0;
    quad.g0 = sprt->g0;
    quad.b0 = sprt->b0;
    quad.clut = sprt->clut;
    quad.tpage = g_004c68cc;
    quad.code = (u8)(sprt->code | 1);

    sprt->x0 = (short)(int)((float)sprt->x0 * g_004b5c8c);
    sprt->y0 = (short)(int)((float)sprt->y0 * g_004b5c90);
    sw = (int)((float)h * g_004b5c8c);
    sh = (int)((float)w * g_004b5c90);

    /* vertex 1 */
    fy = (float)sprt->y0 - g_004aa640;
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
    quad.uv0 = (u8)(sprt->v0 - 1);

    /* vertex 2 */
    fy = (float)sprt->y0 - g_004aa640;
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
    quad.uv1 = (u8)(sprt->v0 - 1);

    /* vertex 3 */
    sh = (short)sh;
    {
        float fy = (float)(sprt->y0 + sh) - g_004aa648;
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
    quad.uv2 = (u8)(sprt->v0 + (u8)w + 1);

    /* vertex 4 via fn_468d10 */
    quad.v3 = fn_468d10(g_00546c50,
                        (float)(sprt->x0 + sw),
                        (float)(sprt->y0 + sh) - g_004aa648,
                        1.0f, 0.0f, 0.0f, 1.5f);
    quad.u3 = (u8)((u8)h + sprt->u0);
    quad.uv3 = (u8)(sprt->v0 + (u8)w + 1);

    fn_482bf0(&quad, 4, arg2);
    return 1;
}
