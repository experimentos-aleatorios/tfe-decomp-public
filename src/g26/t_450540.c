/*
 * PORT NOTES:
 * - PC.EXE VA 0x00450540..0x004507aa (TU 26, GAME region).
 * - __fastcall: ecx = Ctx *ctx, edx = Prim *prim, two stack args
 *   (first unused, second = mode); ret 8.
 * - Builds an effect/particle state from the primitive, fades it using the
 *   global level byte, then dispatches on `mode` (1 / 21).
 */
typedef struct Ctx {
    unsigned char pad0[0x248];
    unsigned char flag248;
    unsigned char pad249[0x2f2 - 0x249];
    unsigned char mode2f2;
    unsigned char pad2f3[0x305 - 0x2f3];
    unsigned char mode305;
} Ctx;

typedef struct Prim {
    short x0;
    short x2;
    short x4;
} Prim;

typedef struct Obj {
    int pad0;
    int field4;
} Obj;

typedef struct State {
    short code0;
    short code2;
    unsigned char pad04[4];
    Ctx *ctx;
    unsigned char pad0c[4];
    Obj *obj;
    short a14;
    short a16;
    short a18;
    unsigned char pad1a[2];
    short a1c;
    short a1e;
    short a20;
    unsigned char pad22[2];
    short a24;
    short a26;
    short a28;
    unsigned char pad2a[2];
    short a2c;
    short a2e;
    short a30;
    unsigned char pad32[4];
    short a36;
    short a38;
    short a3a;
    unsigned char pad3c[4];
    int a40;
    int a44;
} State;

extern union { unsigned char b; int i; } g_00a366d8;
extern Obj *g_00a31a0c;
extern Obj *g_00a31a10;

extern State *__fastcall fn_450500(void);
extern void __fastcall fn_450490(Ctx *owner, State *ent, int scale);
extern void *__fastcall fn_424b60(void *obj, int type, int a, int b);
extern short __fastcall fn_44f5f0(int a, int b);
extern void __fastcall fn_4507b0(Ctx *self, State *out);

void __fastcall t_450540(Ctx *ctx, Prim *prim, int unused, int mode)
{
    State *s;
    short v;

    s = fn_450500();
    s->a14 = prim->x0;
    v = prim->x2;
    s->a16 = v;
    s->a3a = v;
    s->a18 = prim->x4;
    s->ctx = ctx;
    s->a44 = 0x808080;
    s->a1c = 0x400;
    s->a1e = 0;
    s->a20 = 0x400;
    s->a30 = 0;
    s->a2e = 0;
    s->a2c = 0;
    fn_450490(ctx, s, 0x18);

    if (ctx->flag248 & 1) {
        if (ctx->mode305 == 1 && g_00a366d8.b < 0x3c)
            g_00a366d8.b <<= 2;
        if ((255 - (g_00a366d8.i & 0xff)) / 10 != 0) {
            s->a24 += s->a24 / ((255 - (g_00a366d8.i & 0xff)) / 10) + s->a24 / 4;
            s->a28 += s->a28 / ((255 - (g_00a366d8.i & 0xff)) / 10) + s->a28 / 4;
        } else {
            s->a24 *= 2;
            s->a28 *= 2;
        }
        s->a26 = (short)((g_00a366d8.b & 0xff) / (mode == 21 ? 8 : 10));
    } else {
        s->a26 = 0;
        switch (ctx->mode2f2) {
        case 6:
            s->a24 <<= 1;
            s->a28 <<= 1;
            break;
        case 0x15:
            s->a24 = 0;
            s->a28 = 0;
            break;
        default:
            if (mode == 1) {
                s->a24 <<= 1;
                s->a28 <<= 1;
            }
            break;
        }
    }

    switch (mode) {
    case 1:
        s->obj = g_00a31a0c;
        if (g_00a31a0c != 0) {
            s->a36 = fn_44f5f0(s->obj->field4, 0);
            s->code2 = 0x103;
            s->code0 = 9;
            s->a40 = 1;
            s->a38 = 0xa;
            fn_4507b0(ctx, s);
        }
        break;
    case 21:
        s->obj = g_00a31a10;
        if (g_00a31a10 != 0) {
            s->a36 = fn_44f5f0(s->obj->field4, 0);
            s->code2 = 0x10b;
            s->code0 = 8;
            if (ctx->flag248 & 1)
                s->a40 = 0x32;
            else
                s->a40 = 0x64;
            s->a38 = 0x10;
            if (ctx->mode2f2 < 2)
                fn_424b60(&s->a14, 7, 0x808080, 0);
            fn_4507b0(ctx, s);
        }
        break;
    }

    g_00a366d8.b = 0;
    if (ctx->flag248 & 1)
        s->code2 |= 0x400;

    (void)unused;
}
