#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004317b0..0x004319b0 (TU 16, 513 B code / 528 B span).
 */
typedef struct ValueOwner {
    char pad00[0x20];
    int  field20;
    char pad24[0x60 - 0x24];
    void *field60;
    char pad64[0x200 - 0x64];
    int  field200;
    char pad204[4];
    int  field208;
} ValueOwner;

typedef struct Obj4c6560 {
    char pad00[0x60];
    void *field60;
    char pad64[0x200 - 0x64];
    int  field200;
    char pad204[4];
    int  field208;
    char pad20c[0x248 - 0x20c];
    unsigned int field248;
    unsigned int field24c;
    unsigned int field250;
} Obj4c6560;

extern Obj4c6560 *g_004c6560;
extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern short g_00a2d8a0;
extern short g_00a2d8a4;
extern short g_00a2d8a8;
extern int g_00a371e4;
extern int g_00a37240;
extern short g_00a37244;
extern short g_00a371e8;

extern int __fastcall fn_41ad00(ValueOwner *owner);
extern void __fastcall fn_40c460(void *src, short *dst);
extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_44bed0(int a, int b, int c, int d);
extern int __fastcall fn_441530(int x);

typedef struct LocalFrame { int r; short local[3]; } LocalFrame;

int __fastcall t_4317b0(ValueOwner *self, int param2, int limit, short *in, short *out)
{
    struct { int r; short local[3]; } f;
    Obj4c6560 *obj;
    unsigned int flags;
    int tmp;
    int dist;
    int dx;
    int dy;
    int angle;
    int edi;
    int t;
    int res;
    int ang2;
    int bx;

    obj = g_004c6560;
    flags = obj->field24c;
    f.r = 0;
    if (flags & 0x20000) {
        return 0;
    }
    if (obj->field248 & 0x12080000) {
        return 0;
    }
    if (obj->field250 & 0x2000) {
        return 0;
    }

    g_00a2d880 = in[0];
    g_00a2d884 = in[1];
    g_00a2d888 = in[2];

    tmp = fn_41ad00(self);

    fn_40c460(g_004c6560->field60, f.local);

    dx = self->field200 - g_004c6560->field200;
    dy = self->field208 - g_004c6560->field208;
    dx >>= 8;
    dy >>= 8;
    dist = dx * dx + dy * dy;

    if (dist >= limit) {
        return 0;
    }

    edi = (fn_41ae90(dx, dy) - 0x800) << 4;
    t = param2 << 15;

    res = t / 180;
    if (fn_44bed0(tmp, edi, res, dist) == 0) {
        goto fail;
    }

    bx = in[1] - f.local[1];
    ang2 = (fn_41ae90(fn_41ae40(dist), bx) - 0x400) << 4;

    if (fn_44bed0(0, ang2, 0x2000, dist) == 0) {
        return 0;
    }

    g_00a2d890 = f.local[0];
    g_00a2d894 = f.local[1];
    g_00a2d898 = f.local[2];

    if (fn_441530(7)) {
        out[0] = g_00a2d8a0;
        out[1] = g_00a2d8a4;
        out[2] = g_00a2d8a8;
        f.r = 1;
    } else {
        g_00a371e4 = (int)g_004c6560;
        edi += 0x9c4;
        g_00a37240 = dist;
        g_00a37244 = (short)edi;
        g_00a371e8 = (short)ang2;
    }

fail:
    return (short)f.r;
}
