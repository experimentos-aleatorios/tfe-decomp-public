#include <string.h>
/*
 * PORT NOTES: t_429c30 (PC.EXE 0x00429c30, TU 13 / GAME)
 * __fastcall, ecx=self. Copies the object's 8-byte vector into a scratch vector
 * T422d50Self (int store / short read), rotates it by the camera-relative
 * angle, hands it to fn_422d50, then updates lifetime/scale and submits a quad.
 */
typedef struct SVECTOR {
    short x, y, z, pad;
} SVECTOR;

typedef union USVEC {
    int i[2];
    short s[4];
} USVEC;

typedef struct T422d50Self {
    char pad0[0x14];
    USVEC pos;          /* 0x14 */
    short field1c[6];   /* 0x1c */
    char pad28[0x20];
} T422d50Self;

typedef struct TCtx {
    char pad0[0x20];
    int field20;        /* 0x20 */
    char pad24[0x220];
    int field244;       /* 0x244 */
} TCtx;

typedef struct T429c30 {
    short alive;        /* 0x00 */
    char pad02[2];
    short field04;      /* 0x04 */
    short field06;      /* 0x06 */
    TCtx *ctx;          /* 0x08 */
    char pad0c[8];
    USVEC pos;          /* 0x14 */
    char pad1c[0x1a];
    short field36;      /* 0x36 */
    short field38;      /* 0x38 */
} T429c30;

extern unsigned short g_00a365de;
extern short g_00a5c660;
extern short g_00a5c664;
extern short g_00a5c66a;
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern void __fastcall fn_422d50(T422d50Self *self);
extern void __fastcall fn_425880(void *a1, void *a2, void *a3, void *a4, unsigned int c, unsigned int t0, unsigned int t1, int h, int w, int prim);

void __fastcall t_429c30(T429c30 *self)
{
    struct {
        SVECTOR verts[4];
        T422d50Self local;
    } frame;
    TCtx *ctx;
    int dz;
    int dx;
    int angle;
    int color;
    short v;

    ctx = self->ctx;
    if (ctx->field244 == 0 || ctx->field20 == 0) {
        self->alive = 0;
        return;
    }

    frame.local.pos.i[0] = self->pos.i[0];
    frame.local.pos.i[1] = self->pos.i[1];
    frame.local.field1c[1] = -g_00a5c66a;
    frame.local.field1c[2] = self->field04;
    frame.local.field1c[0] = 0;

    dz = -((int)g_00a5c664 + frame.local.pos.s[2]);
    dx = frame.local.pos.s[0] + (int)g_00a5c660;
    angle = (fn_41ae90(dx, dz) + 0x400) << 4;
    frame.local.pos.s[0] += (short)((fn_40cff0(angle) << 5) >> 14);
    frame.local.pos.s[2] += (short)((fn_40d010(angle) << 5) >> 14);
    fn_422d50(&frame.local);

    color = 0x80;
    v = (short)((self->field38 << 1) + 0x0f);
    self->field38 = v;
    if (v > 0x20) {
        short old6;
        old6 = self->field06;
        self->field38 = 0x20;
        color = 0x80 - old6;
        self->field06 = (short)(old6 + 0x1a);
        if (color <= 0) {
            self->alive = 0;
            return;
        }
    }

    self->field04 += 0x84;
    frame.verts[0].z = 0;
    frame.verts[2].y = (short)-self->field38;
    frame.verts[3].y = (short)-self->field38;
    frame.verts[1].x = (short)-self->field38;
    frame.verts[3].x = (short)-self->field38;
    frame.verts[2].x = frame.verts[0].x = frame.verts[1].y = frame.verts[0].y = self->field38;
    frame.verts[1].z = 0;
    frame.verts[2].z = 0;
    frame.verts[3].z = 0;

    {
        unsigned char c = (unsigned char)color;
        fn_425880(&frame.verts[3], &frame.verts[2], &frame.verts[1], &frame.verts[0],
                  (((c << 8) | c) << 8) | c,
                  ((int)self->field36 << 16) | 0xff80,
                  (((unsigned int)g_00a365de + 0xffffu) << 16) | 0x20ffbf,
                  0xc080, 0xc0bf, ctx->field244);
    }
}
