#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457680..0x00457840 (GAME / TU 26), 446 B code / 448 B span.
 * - Semantics: __fastcall(ecx=src descriptor, edx=16-bit pixels). Converts 16-bit
 *   pixels to RGB555 (mode 4) or RGB565 (mode 0x10) depending on gfx mode and blits
 *   through g_005ea754->fn128 to (0,0,320,240), then releases the raster.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: Model opaque global context `g_00a86160` as `typedef struct Ctx45d6d0 { Obj45d840 *cur; } Ctx45d6d0;` so `g_00a86160.cur->field_2c` matches cleanly without raw `*(int *)(*(char **)...)` casts.
 */

typedef struct Obj45d840 {
    int field_00;
    int field_04;
    int field_08;
    void *field_0c;
    char pad10[0x1c];
    unsigned int field_2c;
} Obj45d840;

typedef struct Ctx45d6d0 {
    Obj45d840 *cur;
} Ctx45d6d0;

typedef struct SrcDesc {
    char pad0[4];
    short width;
    short height;
} SrcDesc;

typedef struct Rect4 {
    int left;
    int top;
    int right;
    int bottom;
} Rect4;

typedef struct GfxObj {
    int type;
    char pad04[0x124];
    void (__fastcall *fn128)(Obj45d840 *obj, Rect4 *src, Rect4 *dst);
} GfxObj;

extern GfxObj *g_005ea754;
extern Ctx45d6d0 g_00a86160;

extern Obj45d840 *__fastcall fn_45d6d0(void *ctx, int w, int h, int depth, int flags);
extern void __fastcall fn_45e770(Obj45d840 *obj);
extern int __fastcall fn_45e7e0(Obj45d840 *obj);
extern void __fastcall fn_45d840(Obj45d840 *obj);

int __fastcall t_457680(SrcDesc *src, unsigned short *pixels)
{
    Obj45d840 *obj;
    int mode;
    unsigned short *q;
    Rect4 dstRect;
    Rect4 srcRect;

    if (g_005ea754->type == 4)
        mode = 0x10;
    else
        mode = g_00a86160.cur->field_2c;

    obj = fn_45d6d0(&g_00a86160, src->width, src->height, 0x10, 8);
    obj->field_2c = mode;

    if (mode == 4) {
        unsigned short *row;
        int y;
        fn_45e770(obj);
        row = (unsigned short *)obj->field_0c;
        for (y = 0; y < src->height; y++) {
            int x;
            for (x = 0; x < src->width; x++) {
                int v = *pixels++;
                int b = v & 0x1F, g = (v >> 5) & 0x1F, r = (v >> 10) & 0x1F;
                row[x] = (unsigned short)(((b << 5) | g) << 5 | r);
            }
            row = (unsigned short *)((char *)row + obj->field_00);
        }
        fn_45e7e0(obj);
    } else if (mode == 0x10) {
        int y;
        unsigned short *row;
        fn_45e770(obj);
        q = pixels;
        row = (unsigned short *)obj->field_0c;
        for (y = 0; y < src->height; y++) {
            int x;
            for (x = 0; x < src->width; x++) {
                int v = *q++;
                int b = v & 0x1F, g = (v >> 5) & 0x1F, r = (v >> 10) & 0x1F;
                row[x] = (unsigned short)(((b << 5) | g) << 6 | r);
            }
            row = (unsigned short *)((char *)row + obj->field_00);
        }
        fn_45e7e0(obj);
    }

    srcRect.left = 0;
    srcRect.top = 0;
    srcRect.right = src->width;
    srcRect.bottom = src->height;
    dstRect.left = 0;
    dstRect.top = 0;
    dstRect.right = 0x140;
    dstRect.bottom = 0xF0;

    g_005ea754->fn128(obj, &srcRect, &dstRect);
    fn_45d840(obj);
    return 0;
}
