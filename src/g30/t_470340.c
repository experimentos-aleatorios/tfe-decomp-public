/* PORT NOTES:
 * Target: PC.EXE VA 0x00470340..0x0047052F (490 B code / 496 B span, TU 30, GAME).
 */
#include <string.h>
#pragma intrinsic(memcpy)

typedef struct Rect { int left; int top; int right; int bottom; } Rect;
typedef struct Surface {
    int field_00;
    int width;
    int height;
    unsigned char *pixels;
    unsigned int field_10;
    int field_14;
    int field_18;
    int pitch;
    int field_20;
    int field_24;
    int field_28;
    int bpp;
    int field_30;
    int field_34;
} Surface;

extern int g_004b5c68;
extern int g_004b5c6c;
extern unsigned char g_00a86160[];
extern const float g_004aa518;
extern const float g_004aa51c;
extern char g_004b8cbc[];

extern void __fastcall fn_462200(void);
extern Surface *__fastcall fn_45d6d0(void *ctx, int w, int h, int depth, int flags);
extern void __fastcall fn_45d840(Surface *obj);
extern void __fastcall fn_45e1f0(void *ctx, Surface *dst, int x, int y, int w, int h, int a, int b, int c);
extern void __fastcall fn_45e770(Surface *obj);
extern void __fastcall fn_45e7e0(Surface *obj);
extern void __fastcall fn_46b070(Surface *dst, Surface *src, Rect *dstRect, Rect *srcRect, int mode);
extern int __stdcall fn_47e130(int arg);
extern int __stdcall fn_47e3b0(int a, int b);
extern int __stdcall fn_47e3d0(int a, int b, int c, int d, int e, int *lock);
extern int __cdecl fn_45b2b0(int a, char *msg);

int __fastcall t_470340(void *ctx, Rect *rect, Rect *scaledRect)
{
    __int64 t64;
    int ctxSave;
    Rect *rectSave;
    float scaleX;
    float scaleY;
    int lock[5];
    int pitchDiv8;
    int row;
    Surface *tmp1;
    Surface *tmp2;
    int w;
    int h;

    *(int *)&t64 = g_004b5c68;
    ctxSave = (int)ctx;
    *((int *)&t64 + 1) = 0;
    rectSave = rect;
    scaleX = (float)t64 * g_004aa518;
    *(int *)&t64 = g_004b5c6c;
    *((int *)&t64 + 1) = 0;
    scaleY = (float)t64 * g_004aa51c;

    fn_462200();

    scaledRect->left   = (int)((float)scaledRect->left   * scaleX);
    scaledRect->top    = (int)((float)scaledRect->top    * scaleY);
    scaledRect->right  = (int)((float)scaledRect->right  * scaleX);
    scaledRect->bottom = (int)((float)scaledRect->bottom * scaleY);

    w = rectSave->right - rectSave->left + 1;
    h = rectSave->bottom - rectSave->top + 1;

    tmp1 = fn_45d6d0(g_00a86160, w, h, 16, 8);
    tmp1->bpp = 16;
    tmp2 = fn_45d6d0(g_00a86160, g_004b5c68, g_004b5c6c, 16, 8);
    tmp2->bpp = 16;

    fn_45e1f0((void *)ctxSave, tmp1, 0, 0, w, h, 0, 0, 0);
    fn_46b070(tmp1, tmp2, rectSave, scaledRect, 0);
    fn_45d840(tmp1);

    if (tmp2->bpp == 16) {
        unsigned char *src;
        unsigned char *dst;

        fn_45e770(tmp2);
        pitchDiv8 = tmp2->pitch >> 3;
        lock[0] = 0x14;
        if (fn_47e3d0(1, 1, 0, 0, 0, lock) == 0) {
            fn_45b2b0(0, g_004b8cbc);
        }
        src = tmp2->pixels;
        dst = (unsigned char *)lock[1];
        row = 0;
        if ((unsigned int)g_004b5c6c > 0) {
            do {
                memcpy(dst, src, pitchDiv8 * g_004b5c68);
                src += tmp2->field_00;
                dst += lock[2];
                row++;
            } while ((unsigned int)row < (unsigned int)g_004b5c6c);
        }
        fn_47e3b0(1, 1);
        fn_45e7e0(tmp2);
        fn_45d840(tmp2);
        fn_47e130(0);
        return 1;
    }
    return 0;
}
