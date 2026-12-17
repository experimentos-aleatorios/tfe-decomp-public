#include <stddef.h>

/* PORT NOTES:
 * Target: PC.EXE 0x0046aa50..0x0046aedc (TU 28, GAME, MSVC 5.0 SP3 /Gr /O2).
 * Quad emitter in the g_00546c50 / g_005d9410 vertex pool: scales the source
 * point, appends three flagged vertices, draws the fourth one through
 * fn_468d10, records the XOR-encoded handles and colour bytes in the Obj46
 * descriptor `out`, then registers it via fn_46a470(&out, 4, param).
 * Idiom shared with verified src/g81/t_4802f0.c (reload v before each store,
 * block-scoped vy/vx for the clip codes, v = g_005d9410++ for the handle).
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Obj28 {
    unsigned char pad00[4];
    unsigned char b04, b05, b06, flags07;
    short x0;             /* +0x08 */
    short y0;             /* +0x0a */
    u8 b0c;               /* +0x0c */
    u8 b0d;               /* +0x0d */
    u16 w0e;              /* +0x0e */
} Obj28;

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

typedef struct Obj46 {
    unsigned char pad00[4];
    unsigned char b04, b05, b06, flags07;
    u32 dw08;
    u8 b0c, b0d;
    u16 w0e;
    u32 dw10;
    u8 b14, b15;
    u16 w16;
    u32 dw18;
    u8 b1c, b1d;
    unsigned char pad1e[2];
    u32 dw20;
    u8 b24, b25;
} Obj46;

extern int g_004b5c70;
extern int g_004b5c74;
extern float g_004b5c8c;
extern float g_004b5c90;
extern const char g_004b5cf8[];
extern u16 g_004c68cc;
extern VVert g_00546c50[];
extern VVert *g_005d9410;

extern int __cdecl fn_45b2b0(int a1, const char *a2);
extern u32 __fastcall fn_468d10(void *pool, float x, float y, float z,
                                float f0c, float f10, float f14);
extern void __fastcall fn_46a470(Obj46 *o, int nverts, int arg2);

int __fastcall t_46aa50(Obj28 *obj, int param, int h, int w)
{
    Obj46 out;
    int sw, sh;
    float fx, fy;
    VVert *v;
    int cx, cy, mx, my;

    h--;
    w--;
    out.w0e = obj->w0e;
    out.w16 = g_004c68cc;
    out.flags07 = (u8)((out.flags07 & 0xfd) | 1);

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
    v = g_005d9410; v->z = 10.0f;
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
    out.dw08 = (u32)v ^ 0xa5a5a5a5u;
    out.b0c = obj->b0c;
    out.b0d = obj->b0d;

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
    v = g_005d9410; v->z = 10.0f;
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
    out.dw10 = (u32)v ^ 0xa5a5a5a5u;
    out.b14 = (u8)((u8)h + obj->b0c);
    out.b15 = obj->b0d;

    /* vertex 3 */
    sh = (short)sh;
    {
        float fy = (float)(obj->y0 + sh);
        fx = (float)obj->x0;
        if (g_005d9410 >= &g_00546c50[15000]) {
            fn_45b2b0(0, g_004b5cf8);
        }
        v = g_005d9410; v->x = fx;
        v = g_005d9410; v->y = fy;
    }
    v = g_005d9410; v->f0c = 0.0f;
    v = g_005d9410; v->f10 = 0.0f;
    v = g_005d9410; v->f14 = 1.5f;
    v = g_005d9410; v->z = 10.0f;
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
    out.dw18 = (u32)v ^ 0xa5a5a5a5u;
    out.b1c = obj->b0c;
    out.b1d = (u8)((u8)w + obj->b0d);
    out.dw20 = fn_468d10(g_00546c50,
                         (float)(obj->x0 + sw),
                         (float)(obj->y0 + sh),
                         10.0f, 0.0f, 0.0f, 1.5f);
    out.b24 = (u8)h;
    out.b24 += obj->b0c;
    out.b25 = (u8)w;
    out.b25 += obj->b0d;
    fn_46a470(&out, 4, param);
    return 1;
}
