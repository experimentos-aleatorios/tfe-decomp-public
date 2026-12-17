#include <math.h>
/*
 * probes/r_446b30/DRAFT.c -- Clean C reconstruction of 0x00446b30 (DRAFT, 864/864 B, diff=270)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00446b30..0x00446e90 (850 B code / 864 B span, TU 24, GAME).
 * - Semantics: Copies global transform matrices/translation from g_00a5c680 to
 *   g_00546bf8/g_546bd8/g_00546c38..40, computes base color via fn_4469c0,
 *   transforms sub->pos into g_5d9418 + translation and projects via fn_45ef80,
 *   applies ctx->f2ed/f30f fade/flash via fn_44d2b0 / fn_446af0, applies depth
 *   fog toward g_00546bcc when z > 0xbea, and stores result into ctx->color_258.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Status: Exact 864/864 B span, lawcheck CLEAN, PLANT OK.
 *   Remaining 270 differing bytes stem from `ctx` being allocated to `edi`
 *   instead of `ebp` (push edi deferred to 0x446bd9 in target) and `g_00546bcc`
 *   being cached in `ebx` instead of read per-channel + `t`/`inv_t` swap.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

typedef struct Vec3s {
    short x;
    short pad0;
    short y;
    short pad1;
    short z;
    short pad2;
} Vec3s;

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct S {
    int f0;
    int f4;
    int f8;
} S;

typedef struct Color4 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;

typedef struct GlobalCtxA5C680 {
    Mat3x3s m0;
    short pad12;
    int tx;
    int ty;
    int tz;
    u8 pad20[0x20];
    Mat3x3s m40;
} GlobalCtxA5C680;

typedef struct Ctx446b30 {
    u8 pad0[0x248];
    u32 flags_248;
    u8 pad24c[0xc];
    Color4 color_258;
    u8 pad25c[0x60];
    short f2bc;
    u8 pad2be[0x2f];
    char f2ed;
    u8 pad2ee[0x21];
    u8 f30f;
} Ctx446b30;

typedef struct Sub446b30 {
    u8 pad0[0x10];
    SVector pos;
} Sub446b30;

extern GlobalCtxA5C680 g_00a5c680;
extern Mat3x3s g_546bd8;
extern Mat3x3s g_00546bf8;
extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;
extern SVector g_546b60;
extern S g_5d9418;
extern SVector g_546b96[4];
extern short g_00546bae;
extern int g_546bb8;
extern Color4 g_00546b78;
extern short g_00546b7c;
extern short g_00546b7e;
extern short g_00546b80;
extern int g_00546b84;
extern int g_00546b88;
extern int g_00546b8c;
extern short g_00546b94;
extern Color4 g_00546bcc;
extern unsigned char g_00546bcd;
extern unsigned char g_00546bce;

extern void __fastcall fn_40bd90(Mat3x3s *m, Vec3s *v, int *out);
extern void __fastcall fn_4469c0(int id, Color4 *color, int flag);
extern void __fastcall fn_446af0(u8 *color, int fade);
extern void __fastcall fn_44d2b0(Ctx446b30 *ctx);
extern void __fastcall fn_45ef80(S *p, SVector *v, float s);

int __fastcall t_446b30(Ctx446b30 *ctx, Sub446b30 *sub, Color4 color, int *out)
{
    int z;

    *out = 0;

    g_00546bf8 = g_00a5c680.m40;
    g_546bd8 = g_00a5c680.m0;
    g_00546c38 = g_00a5c680.tx;
    g_00546c3c = g_00a5c680.ty;
    g_00546c40 = g_00a5c680.tz;

    fn_4469c0(ctx->f2bc, &color, 1);

    g_546b60 = sub->pos;
    fn_40bd90(&g_546bd8, (Vec3s *)&g_546b60, (int *)&g_5d9418);

    g_5d9418.f0 += g_00546c38;
    g_5d9418.f4 += g_00546c3c;
    g_5d9418.f8 += g_00546c40;
    g_00546bae = (short)g_5d9418.f8;
    fn_45ef80(&g_5d9418, &g_546b96[0], 1.0f);

    g_546bb8 = g_5d9418.f8 / 4;
    z = g_00546bae;

    if (ctx->flags_248 & 0x2000000) {
        if (ctx->f2ed == -1) {
            fn_44d2b0(ctx);
            *(u32 *)&color = 0;
        } else {
            if (ctx->f2ed & 2) {
                ctx->f30f = (u8)(ctx->f30f + (-((int)ctx->f30f) >> 1));
            } else {
                ctx->f30f = (u8)(ctx->f30f + ((0x40 - (int)ctx->f30f) >> 1));
            }
            if (color.r + ctx->f30f > 0xff) {
                color.r = 0xff;
            } else {
                color.r += ctx->f30f;
            }
            if (color.g + ctx->f30f > 0xff) {
                color.g = 0xff;
            } else {
                color.g += ctx->f30f;
            }
            if (color.b + ctx->f30f > 0xff) {
                color.b = 0xff;
            } else {
                color.b += ctx->f30f;
            }
            fn_446af0(&color.r, (u8)ctx->f2ed);
            ctx->f2ed += 0xf;
        }
    }

    if (z > 0xbea) {
        short t = (short)((z - 0xbea) * 4);
        int r, g, b;

        g_00546b78 = color;
        g_00546b94 = t;

        r = (color.r * (0x1000 - t) + (*(int *)&g_00546bcc & 0xff) * t) >> 12;
        g = (color.g * (0x1000 - t) + g_00546bcd * t) >> 12;
        b = (color.b * (0x1000 - t) + g_00546bce * t) >> 12;

        if (r > 0xff) {
            r = 0xff;
        } else if (r < 0) {
            r = 0;
        }
        if (g > 0xff) {
            g = 0xff;
        } else if (g < 0) {
            g = 0;
        }
        if (b > 0xff) {
            b = 0xff;
        } else if (b < 0) {
            b = 0;
        }

        g_00546b78.r = (u8)r;
        g_00546b78.g = (u8)g;
        g_00546b7c = g_00546b78.r;
        g_00546b84 = g_00546b7c;
        g_00546b78.b = (u8)b;
        g_00546b7e = g_00546b78.g;
        g_00546b88 = g_00546b7e;
        g_00546b80 = g_00546b78.b;
        g_00546b8c = g_00546b80;
        color = g_00546b78;
    }
    ctx->color_258 = color;
    return *(int *)&color;
}
