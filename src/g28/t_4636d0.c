#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */
typedef struct ModeInfo { int field0; int field4; int field8; char pad0c[0x10]; int field1c; } ModeInfo;
typedef struct ModeRec { int w; int h; int bpp; } ModeRec;
extern int g_005e9d60;
extern int g_005e9eb8;
typedef struct CountState { int reserved; int count; } CountState;
extern CountState g_005e9eb4;
extern ModeRec g_005e9df8[16];
extern int g_005ea328[16];
extern void *g_005ea380;
extern void __fastcall fn_45cad0(void *ctx, void *cb);
extern int __fastcall fn_466410(void *ctx);
extern int __fastcall fn_4637c0(int w, int h, int bpp);
void __fastcall t_4636f0(ModeInfo *info);
int __fastcall t_4636d0(void *ctx)
{
    g_005e9eb8 = 0;
    g_005ea380 = ctx;
    fn_45cad0(ctx, (void *)t_4636f0);
    return 1;
}
void __fastcall t_4636f0(ModeInfo *info)
{
    int ratio;
    int size;
    int extra;
    int idx;
    extra = 0;
    ratio = (info->field4 << 8) / info->field8;
    if (info->field1c != 16) return;
    if (ratio <= 0x153) return;
    if (ratio >= 0x156) return;
    if (g_005e9eb8 >= 16) return;
    size = fn_466410(g_005ea380);
    if (size == 0) {
        size = fn_4637c0(info->field4, info->field8, 16);
        extra = size - 0x14c080;
    }
    if (size <= 0x14c080) return;
    idx = g_005e9eb8;
    g_005e9df8[idx].w = info->field4;
    g_005e9df8[idx].h = info->field8;
    g_005e9df8[idx].bpp = info->field1c;
    g_005e9eb4.count = g_005e9eb4.count + 1;
    if (extra >= (g_005e9d60 >> 3) * info->field8 * info->field4)
        g_005ea328[idx] = 1;
    else
        g_005ea328[idx] = 0;
}
