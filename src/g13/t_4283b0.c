/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x004283b0 (TU 13, GAME)
 * MSVC 5.0 SP3 /nologo /Gr /O2 /c
 *
 * __fastcall: ecx = self
 * Frame: 0x18 bytes locals (two 12-byte color buffers)
 * Callees: fn_422d50 (verified, __fastcall), fn_427a40 (__fastcall, 3 stack args)
 */

#include <stddef.h>

typedef struct TCtx {
    char pad0[0x20];
    int field20;
    char pad24[0x1dc];
    int field200;
    int field204;
    int field208;
    char pad20c[0x38];
    void *field244;
} TCtx;

typedef struct TSpark {
    short alive;
    short pad02;
    short field04;
    short field06;
    TCtx *ctx;
    char pad0c[0x08];
    short x;
    short y;
    short z;
    char pad1a[0x26];
    int timer;
} TSpark;

extern void __fastcall fn_422d50(TSpark *self);
extern void __fastcall fn_427a40(void *ctx244, int edxParam, int a, int b, void *c);

extern unsigned short g_00a365de;
extern unsigned short g_00a36606;

void __fastcall t_4283b0(TSpark *self)
{
    TCtx *ctx;
    int timer;
    int brightness;
    int d2;
    unsigned short ax;
    unsigned short bx;
    unsigned char buf1[12];
    unsigned char buf2[12];

    ctx = self->ctx;
    if (ctx->field244 != 0 && ctx->field20 != 0) {

    self->x = (short)(-ctx->field200 >> 8);
    self->y = (short)(ctx->field204 >> 4);
    self->z = (short)(ctx->field208 >> 8);
    fn_422d50(self);

    timer = self->timer;

    brightness = 128 - ((timer << 7) / 21845);
    if (brightness < 0) {
        brightness = 0;
    }

    d2 = (timer * 364) / 5461;

    if (d2 > 0x16c) {
        int newTimer;

        newTimer = timer / 7 + timer + 0x100;
        self->timer = newTimer;

        buf1[10] = 0xff;
        buf1[1] = 0xff;
        buf1[8] = 0xff;

        bx = g_00a36606;
        buf1[9] = 0xff;
        ax = (unsigned short)(g_00a365de - 1);
        ax = (unsigned short)(ax | 0x20);

        buf1[4] = 0xe0;
        buf1[5] = 0xe0;
        buf1[11] = 0xe0;
        buf1[0] = 0xe0;
        *(unsigned short *)(buf1 + 6) = ax;
        *(unsigned short *)(buf1 + 2) = bx;

        buf2[4] = 0xc0;
        buf2[10] = 0xdf;
        buf2[5] = 0xe0;
        buf2[11] = 0xe0;
        buf2[0] = 0xc0;
        buf2[1] = 0xff;
        buf2[8] = 0xdf;
        buf2[9] = 0xff;
        *(unsigned short *)(buf2 + 6) = ax;
        *(unsigned short *)(buf2 + 2) = bx;

        if (self->field04 == (short)0xe0) {
            int color;
            color = (brightness << 8) | brightness;
            color = (color << 8) | brightness;
            fn_427a40(ctx->field244, timer + 0x38e, timer, color, buf1);
        } else if (self->field06 != 0) {
            int c2;
            int color;
            c2 = brightness & (char)0xfc;
            color = (c2 << 8) | c2;
            color = color << 6;
            color = color | (brightness >> 1);
            fn_427a40(ctx->field244, timer + 0xea9c, timer, color, buf1);
        } else {
            int color;
            color = (brightness << 8) | brightness;
            color = (color << 8) | brightness;
            fn_427a40(ctx->field244, timer + 0xea9c, timer, color, buf2);
        }

        if (self->timer >= 0x5c71) {
            self->alive = 0;
        }
    } else {
        self->timer = timer / 7 + timer + 0x100;
    }
    } else {
        self->alive = 0;
    }
}
