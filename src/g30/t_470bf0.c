/*
 * probes/r_470bf0/cand.c
 */
#include <stddef.h>

typedef struct Surface {
    int field_00;
    int width;
    int height;
    int field_0c;
    unsigned int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
} Surface;
typedef struct Rect {
    int left;
    int top;
    int right;
    int bottom;
    int size;
} Rect;

extern int g_004b5c68;
extern int g_004b5c6c;
extern int g_007a09bc;
extern Surface *g_00a86160;
extern const float g_004aa520;
extern const float g_004aa524;

extern void __fastcall fn_46b070(Surface *dst, Surface *src, Rect *dstRect, Rect *srcRect, int mode);

int __fastcall t_470bf0(Surface *dst, Rect *dstRect, Rect *srcRect)
{
    double scaleX = (float)(unsigned int)g_004b5c68 * g_004aa520;
    float scaleY = (float)((float)(unsigned int)g_004b5c6c * g_004aa524);
    int bottom;

    srcRect->left   = (int)(srcRect->left   * scaleX);
    srcRect->top    = (int)(srcRect->top    * scaleY);
    srcRect->right  = (int)(srcRect->right  * scaleX);
    bottom = (int)(srcRect->bottom * scaleY);

    {
        Rect *rect = srcRect;
        rect->bottom = bottom;
        fn_46b070(dst, (Surface *)g_00a86160, dstRect, rect, 0);
    }
    fn_46b070(dst, (Surface *)g_007a09bc, dstRect, srcRect, 0);
    return 1;
}