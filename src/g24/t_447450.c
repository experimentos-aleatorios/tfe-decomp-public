/* PORT NOTES:
 * Target: PC.EXE @ 0x00447450..0x00447870 (TU 24, GAME, 1049 B code / 1056 B span).
 * Semantics: hierarchical 3D scene-graph object renderer. Extracts render flag
 * bit 1 and initial RGB color from ctx->field_20; when flags bit 0 is set,
 * updates transform matrices/light tables, computes object depth via
 * fn_40bd90/fn_45ef80, and applies distance fog (> 3050) or near fade (< 700).
 * Builds an 8-level intensity ramp colors[0..7] via a descending 7-step loop,
 * then iteratively walks the RenderObj sibling/child tree using an 8-slot stack,
 * transforming vertices into verts[84] and submitting primitives to fn_446530 /
 * fn_446770.
 * Calling convention: __fastcall (ecx = RenderCtx *, edx = RenderObj *,
 * stack = arg0, flags, arg5; ret 0xc).
 * BREAKTHROUGH: Replacing the synthetic Work packing struct and 3 do-while(0)
 * barriers with plain locals (ColorHead color, unsigned int colors[8],
 * RenderObj *slots[8], SVector verts[84]) plus the authentic 4-line
 * `for (i = 7; i > 0; i--)` loop made MSVC 5.0 Pass 10/11 strength-reduce all
 * 3 RGB steps and auto-pack the trip counter with `sp` at [esp+0x18] (exact
 * 0x308 frame). Then c2_expr_xray.py proved a 1-bit Pass-2 HASH16_TIEBREAK on
 * the fog cg/cb ADDs (`color.c.g * inv + g_00546bcd * s`), resolved cleanly via
 * `#include <string.h>` and hoisting `int s;` so `inv` crosses the 2^k bit
 * boundary -> 0-diff (1056/1056 B, 51/51 relocs, 0 /W3 warnings).
 */
#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SVector { short vx, vy, vz, pad; } SVector;
typedef struct Vec3s { short x, y, z; } Vec3s;
typedef struct Mat3x3s { short m[9]; } Mat3x3s;

typedef struct RenderCtx {
    int field_0;
    u8 pad4[0x1c];
    u32 field_20;
    u8 pad24[4];
    u32 field_28;
    u8 pad2c[5];
    u8 field_31;
    u16 field_32;
} RenderCtx;

typedef struct RenderObj {
    u8 pad0[4];
    struct RenderObj *next;
    u8 pad8[4];
    struct RenderObj *child;
    SVector pos;
    u8 pad18[0x20];
    void *info;
    u8 pad3c[10];
    u8 field_46;
    u8 field_47;
} RenderObj;

typedef struct RenderInfo {
    u8 flags0;
    u8 count1;
    u8 pad2[3];
    u8 flags5;
} RenderInfo;

typedef union ColorHead {
    u32 d;
    struct { u8 r, g, b, a; } c;
} ColorHead;

typedef struct ColorRamp {
    ColorHead head;
    short sr, sg, sb;
    u8 pad[2];
    int ir, ig, ib;
} ColorRamp;

extern SVector g_00546b60;
extern ColorRamp g_00546b78;
extern short g_00546b94;
extern SVector g_00546b96[4];
extern short g_00546bae;
extern int g_00546bb8;
extern int g_00546bcc;
extern unsigned char g_00546bcd;
extern unsigned char g_00546bce;
extern Mat3x3s g_00546bd8;
extern int g_00546c38, g_00546c3c, g_00546c40;
extern int g_005d9418, g_005d941c, g_005d9420;
extern int g_00a2d7e0, g_00a2d7e4;
extern char g_00a5c680[], g_00a5c6c0[];

extern void __fastcall fn_40bd90(Mat3x3s *m, Vec3s *v, int *out);
extern void __fastcall fn_445e70(void *info, RenderObj *obj, SVector *out);
extern void __fastcall fn_446530(void *rec, SVector *verts, int *a, int *b, u8 flags, int shift);
extern void __fastcall fn_446770(void *obj, SVector *verts, void **ot, u32 *colors, u8 flags, int shift);
extern void __fastcall fn_4469c0(int idx, unsigned int *color, int flags);
extern void __fastcall fn_446af0(unsigned char *color, int fade);
extern void __fastcall fn_44de80(RenderCtx *ctx, RenderObj *obj);
extern void __fastcall fn_458580(unsigned short *src);
extern void __fastcall fn_4585e0(void *p);
extern void __fastcall fn_458630(void *p);
extern void __fastcall fn_45ef80(int *pos, SVector *out, float scale);

void __fastcall t_447450(RenderCtx *ctx, RenderObj *obj, int *arg0, unsigned int flags, int arg5)
{
    ColorHead color;
    int i;
    int flag1;
    unsigned int colors[8];
    RenderObj *slots[8];
    SVector verts[84];
    RenderObj *cur;
    int s;

    color.d = ctx->field_20;
    flag1 = (int)((flags >> 1) & 1);

    if (flags & 1) {
        fn_458580((unsigned short *)g_00a5c6c0);
        fn_4585e0(g_00a5c680);
        fn_458630(g_00a5c680);
        fn_4469c0((int)ctx->field_32, &color.d, (ctx->field_28 >> 30) & 1);

        g_00546b60 = obj->pos;
        fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b60, &g_005d9418);

        g_005d9418 += g_00546c38;
        g_005d941c += g_00546c3c;
        g_005d9420 += g_00546c40;
        g_00546bae = (short)g_005d9420;
        fn_45ef80(&g_005d9418, g_00546b96, 1.0f);
        {
            int depth = g_00546bae;
            g_00546bb8 = g_005d9420 / 4;
            if (depth > 3050) {
                depth -= 3050;
                if ((flags & 4) && (obj->field_47 & 4)) {
                    fn_446af0((unsigned char *)&color.d, depth);
                } else {
                    int dist4 = depth << 2;
                    int cr, cg, cb;
                    int inv;
                    s = (short)dist4;
                    inv = 0x1000 - s;
                    g_00546b78.head.d = color.d;
                    g_00546b94 = (short)dist4;
                    cr = (color.c.r * inv + (g_00546bcc & 0xff) * s) >> 12;
                    cg = (color.c.g * inv + g_00546bcd * s) >> 12;
                    cb = (color.c.b * inv + g_00546bce * s) >> 12;
                    if (cr > 255) cr = 255; else if (cr < 0) cr = 0;
                    if (cg > 255) cg = 255; else if (cg < 0) cg = 0;
                    if (cb > 255) cb = 255; else if (cb < 0) cb = 0;
                    g_00546b78.head.c.r = (u8)cr;
                    g_00546b78.head.c.g = (u8)cg;
                    g_00546b78.sr = g_00546b78.head.c.r;
                    g_00546b78.ir = g_00546b78.sr;
                    g_00546b78.head.c.b = (u8)cb;
                    g_00546b78.sg = g_00546b78.head.c.g;
                    g_00546b78.ig = g_00546b78.sg;
                    g_00546b78.sb = g_00546b78.head.c.b;
                    g_00546b78.ib = g_00546b78.sb;
                    color.d = g_00546b78.head.d;
                }
            } else if (depth < 700) {
                if ((flags & 4) && (obj->field_47 & 4)) {
                    fn_446af0((unsigned char *)&color.d, 700 - depth);
                }
            }
        }
    }

    colors[0] = color.d;
    for (i = 7; i > 0; i--) {
        colors[8 - i] = (unsigned int)((((int)(color.d & 0xff0000u) * i) / 8) & 0xff0000)
                      | (unsigned int)((((int)(color.d & 0xff00u) * i) / 8) & 0xff00)
                      | (unsigned int)(((int)(color.d & 0xffu) * i) / 8);
    }

    cur = obj;
    for (;;) {
        if (i) {
            cur = slots[i - 1];
            i--;
        }
        {
            RenderObj **sp = &slots[i];
            do {
                RenderInfo *info = (RenderInfo *)cur->info;
                unsigned char cl = cur->field_46;
                if (cl == 0 || ctx->field_0 == 0 ||
                    !(ctx->field_31 & (1 << (cl - 1)))) {
                    if (info->flags5 & 2) {
                        fn_445e70(info, cur, verts);
                        if (ctx->field_28 & 0x08200000u)
                            fn_44de80(ctx, cur);
                        if ((unsigned int)(g_00a2d7e0 + info->flags0) < 0x280u)
                            fn_446530(info, verts, arg0, (int *)colors, (u8)flag1, arg5);
                        if ((unsigned int)(g_00a2d7e4 + info->count1) < 0x310u)
                            fn_446770(info, verts, (void **)arg0, colors, (u8)flag1, arg5);
                    }
                }
                if (cur->child) {
                    i++;
                    *sp++ = cur->child;
                }
                cur = cur->next;
            } while (cur);
        }
        if (!i) break;
    }
}
