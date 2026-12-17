/*
 * PORT NOTES (PC.EXE @ 0x0044af60, TU 24):
 * - Updates a collectible/effect entity on Ctx44AF60 when flags_250 & 0x8000 is
 *   set and not suppressed by flags_248/250/field_2f7.
 * - Initializes fields 0x310..0x320 and triggers sound slot g_00a37cc4 (0x2666)
 *   on first tick (field_316 == 0); otherwise resolves obj via g_00a690a0 /
 *   g_00a312e4, updates position/rotation/color, renders via fn_447ea0 /
 *   fn_44e840 / fn_447450, and checks proximity (< 0x4000 sq) to player
 *   g_004c6560 to award/collect via fn_4357a0 / fn_44ade0 / fn_44cd50.
 */

typedef struct SubObj44AF60 {
    unsigned char pad0[0x10];
    short field_10;
    short field_12;
    short field_14;
    unsigned char pad16[0x2a];
    short field_40;
    short field_42;
    short field_44;
} SubObj44AF60;

typedef struct Obj44AF60 {
    unsigned char pad0[4];
    SubObj44AF60 *sub;
    unsigned char pad8[0x18];
    unsigned int field_20;
    unsigned char pad24[4];
    unsigned int flags_28;
} Obj44AF60;

typedef struct Ctx44AF60 {
    unsigned char pad0[0x200];
    int x_200;
    unsigned char pad204[4];
    int z_208;
    unsigned char pad20c[0x3c];
    unsigned int flags_248;
    unsigned char pad24c[4];
    unsigned int flags_250;
    unsigned char pad254[0x62];
    short field_2b6;
    unsigned char pad2b8[0x36];
    unsigned char field_2ee;
    unsigned char pad2ef[8];
    unsigned char field_2f7;
    unsigned char pad2f8[0x18];
    short field_310;
    short field_312;
    short field_314;
    short field_316;
    short field_318;
    short field_31a;
    short field_31c;
    short field_31e;
    unsigned int field_320;
} Ctx44AF60;

extern Ctx44AF60 *g_004c6560;
extern int g_00a2d7ec;
extern Obj44AF60 *g_00a312e4[432];
extern short g_00a37cc4;
extern char g_00a5c680[];
extern unsigned short g_00a690a0[];

extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern int __fastcall fn_4357a0(Obj44AF60 *obj);
extern void __fastcall fn_447450(Obj44AF60 *obj, SubObj44AF60 *sub, int a, int b, int c);
extern int __fastcall fn_447ea0(Obj44AF60 *obj, short *rot, unsigned int *colorPtr, int dir);
extern void __fastcall fn_44ade0(int arg);
extern void __fastcall fn_44cd50(Ctx44AF60 *ctx, Obj44AF60 *obj);
extern void __fastcall fn_44e840(SubObj44AF60 *sub, char *a);

void __fastcall t_44af60(Ctx44AF60 *ctx)
{
    Obj44AF60 *obj;
    int dx;
    int dz;

    if (ctx->flags_248 & 0x200000) {
        return;
    }
    if ((ctx->flags_250 & 0x200000) && ctx->field_2f7 != 0) {
        return;
    }
    if (!(ctx->flags_250 & 0x8000)) {
        return;
    }

    if (ctx->field_316 == 0) {
        ctx->field_31c = (short)0x8000;
        ctx->field_310 = (short)(ctx->x_200 >> 8);
        ctx->field_318 = 0x4000;
        ctx->field_31a = 0x4000;
        ctx->field_31e = 0;
        ctx->field_314 = (short)(ctx->z_208 >> 8);
        ctx->field_312 = (short)(-ctx->field_2b6);
        ctx->field_320 = 0x808080;
        if (ctx->field_2ee != 0) {
            ctx->field_316 = ctx->field_2ee;
        } else {
            ctx->field_316 = -1;
        }
        fn_42e740(g_00a37cc4, 0x2666, 2, 0);
        return;
    }

    obj = g_00a312e4[g_00a690a0[ctx->field_316]];
    if (!obj) {
        return;
    }

    ctx->field_312 = (short)(ctx->field_312 - (ctx->field_2b6 + ctx->field_312 + 120) / 4);
    obj->field_20 = ctx->field_320;
    obj->sub->field_10 = (short)(-ctx->field_310);
    obj->sub->field_12 = ctx->field_312;
    obj->sub->field_14 = ctx->field_314;
    obj->sub->field_40 = ctx->field_318;
    obj->sub->field_42 = ctx->field_31a;
    obj->sub->field_44 = ctx->field_31c;
    ctx->field_31e = (short)fn_447ea0(obj, &ctx->field_318, &ctx->field_320, ctx->field_31e);
    fn_44e840(obj->sub, g_00a5c680);
    fn_447450(obj, obj->sub, g_00a2d7ec, 1, 2);

    if (g_004c6560 != 0 && (g_004c6560->flags_248 & 0x40000) != 0) {
        dx = (g_004c6560->x_200 >> 8) - ctx->field_310;
        dz = (g_004c6560->z_208 >> 8) - ctx->field_314;
        if (dx * dx + dz * dz < 0x4000) {
            fn_44ade0(fn_4357a0(obj));
            fn_44cd50(ctx, obj);
            ctx->flags_250 &= ~0x8000;
        }
    }
}
