/*
 * PC.EXE 0x0046b070 -- stretched/clipped surface blit dispatcher.
 *
 * PORT NOTES:
 * - Target: VA 0x0046b070..0x0046b245 (TU 28, GAME).
 * - Calling convention: __fastcall; ecx = destination Surface, edx = source
 *   Surface; stack args: dstRect, srcRect, mode (callee cleans 0xc bytes).
 * - Semantics:
 *     1. Order the destination rect so left <= right and top <= bottom.
 *     2. Bail out when any destination rect edge is negative.
 *     3. Clamp the destination rect to the destination surface extents and the
 *        source rect to the source surface extents.
 *     4. Refuse to blit in alpha mode (mode == 2) after reporting the error.
 *     5. When both surfaces use different pixel formats (field_2c), allocate a
 *        temporary surface sized like the destination rect, render the source
 *        into it, retarget the destination rect to (0,0,w-1,h-1) and continue
 *        with the temporary surface, which is released before returning.
 *     6. Lock the surfaces when either side is wider than 8 bpp, prepare the
 *        blit (fn_462f00) and perform it (fn_46af70) when preparation succeeds,
 *        then unlock again.
 * - Verification: byte exact against the original, lawcheck --strict-code CLEAN.
 */

typedef struct Rect {
    int left;   /* 0x00 */
    int top;    /* 0x04 */
    int right;  /* 0x08 */
    int bottom; /* 0x0c */
} Rect;

typedef struct Surface {
    int field_00;
    int width;            /* 0x04 */
    int height;           /* 0x08 */
    int field_0c;
    unsigned int field_10; /* 0x10 : > 8 when the surface needs locking */
    int field_14;
    int field_18;
    int field_1c;          /* 0x1c : source image descriptor */
    int field_20;
    int field_24;
    int field_28;
    int field_2c;          /* 0x2c : pixel format tag */
    int field_30;
    int field_34;          /* 0x34 : source image handle */
} Surface;

extern const char g_004b7e88[];

extern int __cdecl fn_45b2b0(int code, const char *message);
extern Surface *__fastcall fn_45d6d0(int handle, int w, int h, int desc, int flags);
extern void __fastcall fn_45e1f0(Surface *dst, Surface *src, int left, int top,
                                 int right, int bottom, int a7, int a8, int mode);
extern void __fastcall fn_45e770(Surface *s);
extern void __fastcall fn_45e7e0(Surface *s);
extern int __fastcall fn_462f00(Surface *dst, Surface *src, Rect *dstRect,
                                Rect *srcRect, int flags);
extern int __fastcall fn_46af70(Surface *dst, Surface *src, Rect *dstRect,
                                Rect *srcRect, int mode);
extern void __fastcall fn_45d840(Surface *s);

void __fastcall t_46b070(Surface *dst, Surface *src, Rect *dstRect,
                         Rect *srcRect, int mode)
{
    Surface *tmp;
    int w;
    int h;

    if (dstRect->right < dstRect->left) {
        int t = dstRect->left;
        dstRect->left = dstRect->right;
        dstRect->right = t;
    }
    if (dstRect->bottom < dstRect->top) {
        int t = dstRect->top;
        dstRect->top = dstRect->bottom;
        dstRect->bottom = t;
    }
    if (dstRect->right < 0 || dstRect->bottom < 0 ||
        dstRect->left < 0 || dstRect->top < 0)
        return;
    if (dstRect->left >= dst->width)
        dstRect->left = dst->width - 1;
    if (dstRect->top >= dst->height)
        dstRect->top = dst->height - 1;
    if (dstRect->right >= dst->width)
        dstRect->right = dst->width - 1;
    if (dstRect->bottom >= dst->height)
        dstRect->bottom = dst->height - 1;
    if (srcRect->left >= src->width)
        srcRect->left = src->width - 1;
    if (srcRect->top >= src->height)
        srcRect->top = src->height - 1;
    if (srcRect->right >= src->width)
        srcRect->right = src->width - 1;
    if (srcRect->bottom >= src->height)
        srcRect->bottom = src->height - 1;

    if (mode == 2) {
        fn_45b2b0(8, g_004b7e88);
        return;
    }

    if (dst->field_2c != src->field_2c) {
        w = dstRect->right - dstRect->left + 1;
        h = dstRect->bottom - dstRect->top + 1;
        tmp = fn_45d6d0(src->field_34, w, h, src->field_1c, 8);
        fn_45e1f0(dst, tmp, dstRect->left, dstRect->top,
                  dstRect->right, dstRect->bottom, 0, 0, mode);
        dstRect->top = 0;
        dstRect->left = 0;
        dstRect->right = w - 1;
        dstRect->bottom = h - 1;
        dst = tmp;
    }

    if (src->field_10 > 8)
        fn_45e770(dst);
    if (dst->field_10 > 8)
        fn_45e770(src);

    if (fn_462f00(dst, src, dstRect, srcRect, mode + 4) == 0)
        fn_46af70(dst, src, dstRect, srcRect, mode);

    if (src->field_10 > 8)
        fn_45e7e0(dst);
    if (dst->field_10 > 8)
        fn_45e7e0(src);

    if (dst == tmp)
        fn_45d840(tmp);
}
