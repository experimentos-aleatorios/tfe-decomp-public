#include <windows.h>
#include <dinput.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045e1f0..0x0045e470 (638 B code / 640 B span), TU 27.
 * - Calling convention: __fastcall(Screen *src, Screen *dst, int x0, int y0,
 *   int x1, int y1, int sx, int sy, int mode), ret 0x1c.
 * - Rectangle clip plus surface remap/blit dispatcher. Callee prototypes match
 *   verified sibling TUs; authentic TU-27 Win32/DX5 headers (<windows.h>,
 *   <dinput.h>) provide exact C2 symbol-ID tie-breaking.
 */
typedef struct Vec4i {
    int x;
    int y;
    int z;
    int w;
} Vec4i;

typedef struct Screen {
    unsigned char pad0[0x04];
    int width;
    int height;
    void *field_0c;
    unsigned int format;
    unsigned char pad14[0x08];
    int field_1c;
    unsigned char pad20[0x0c];
    int id;
} Screen;

extern int g_00a866fc;
extern const char g_004b6a80[];

extern int __cdecl fn_45b2b0(int level, ...);
extern void __fastcall fn_45e060(Screen *src, Screen *dst, int x0, int y0,
                                 int x1, int y1, int sx, int sy, int mode);
extern Screen *__fastcall fn_45e770(Screen *s);
extern int __fastcall fn_45e7e0(Screen *s);
extern int __fastcall fn_462f00(Screen *src, Screen *dst, Vec4i *a, Vec4i *b,
                                int mode);
extern void __fastcall fn_471210(Vec4i *this, int a1, int a2, int a3, int a4);
extern void __fastcall fn_473ac0(Screen *src, Screen *dst, int x0, int y0,
                                 int x1, int y1, int sx, int sy, int mode);
extern void __fastcall fn_476370(Screen *src, Screen *dst, int x0, int y0,
                                 int x1, int y1, int sx, int sy);

void __fastcall t_45e1f0(Screen *src, Screen *dst, int x0, int y0, int x1,
                         int y1, int sx, int sy, int mode)
{
    int swap;
    Vec4i part0;
    Vec4i part1;

    if (x1 < x0) { swap = x0; x0 = x1; x1 = swap; }
    if (y1 < y0) { swap = y0; y0 = y1; y1 = swap; }

    if (x1 < 0 || y1 < 0 || x0 >= src->width || y0 >= src->height)
        return;
    if (sx >= dst->width) return;
    if (sy >= dst->height) return;

    if (x0 < 0) { sx -= x0; x0 = 0; }
    if (y0 < 0) { sy -= y0; y0 = 0; }
    if (sx < 0) { x0 -= sx; sx = 0; }
    if (sy < 0) { y0 -= sy; sy = 0; }

    if (x1 + (sx - x0) >= dst->width) x1 = x0 - sx + dst->width - 1;
    if (y1 + (sy - y0) >= dst->height) y1 = y0 - sy + dst->height - 1;

    if (x1 >= src->width) x1 = src->width - 1;
    if (y1 >= src->height) y1 = src->height - 1;

    if (y0 > y1 || x0 > x1 || x1 < 0 || y1 < 0 ||
        x0 >= src->width || y0 >= src->height || sx >= dst->width || sy >= dst->height)
        return;

    if (mode == 2) {
        fn_476370(src, dst, x0, y0, x1, y1, sx, sy);
        return;
    }

    if (src->id == dst->id) {
        if (src->format <= 8 && dst->format <= 8) {
            fn_471210(&part1, x0, y0, x1, y1);
            fn_471210(&part0, sx, sy, x1 + (sx - x0), y1 + (sy - y0));
            if (fn_462f00(src, dst, &part1, &part0, mode) != 0)
                return;
        }
        fn_45e770(src);
        fn_45e770(dst);
        fn_45e060(src, dst, x0, y0, x1, y1, sx, sy, mode);
        fn_45e7e0(src);
        fn_45e7e0(dst);
        return;
    }
    if (g_00a866fc != 0)
        fn_45b2b0(8, g_004b6a80, src->id, dst->id);
    fn_473ac0(src, dst, x0, y0, x1, y1, sx, sy, mode);
}
