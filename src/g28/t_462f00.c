/* PORT NOTES:
 * Target: PC.EXE VA 0x00462f00..0x004633ee (1262 B code / 1264 B span, TU 28, GAME).
 * Semantics: DirectDraw Blt/BltFast wrapper for a source->dest surface copy.
 *   - Rejects surfaces whose lock flag (field_20) is set, logging via fn_45b2b0.
 *   - Queries each surface origin with fn_4624f0 and expands both rectangles by
 *     the origin and by one pixel on the right/bottom edges.
 *   - Retries the blit when the surface was lost (DDERR_SURFACELOST path),
 *     restoring via fn_462720 and returning success when the restore works.
 *   - On the "unsupported blit" error it builds a multi-line diagnostic string
 *     (surface geometry, rects, flags, origins, states) and logs it.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <string.h>
extern int sprintf(char *dst, const char *fmt, ...);
#pragma intrinsic(memcpy, strcpy, strcat)

typedef struct State34 {
    char pad0[0x564];
    unsigned int field_564;
    unsigned int field_568;
} State34;

typedef struct SurfaceVtbl {
    void *pad0[5];
    int (__stdcall *Blt)(void *self, void *lpDestRect, void *lpDDSrc, void *lpSrcRect,
                         unsigned int dwFlags, void *lpDDBltFx);
    void *pad18[1];
    int (__stdcall *BltFast)(void *self, int x, int y, void *lpDDSrc,
                            void *lpSrcRect, unsigned int dwTrans);
} SurfaceVtbl;

typedef struct SurfaceObj {
    SurfaceVtbl *vtbl;
} SurfaceObj;

typedef struct Obj4624f0 {
    char pad0[0x10];
    int field_10;
    SurfaceObj *field_14;
    char pad18[0x8];
    unsigned int field_20;
    char pad24[0x8];
    const char *field_2c;
    char pad30[0x4];
    State34 *p34;
} Obj4624f0;

typedef struct Rect4 {
    int left;
    int top;
    int right;
    int bottom;
} Rect4;

extern const char g_004b716c[];
extern const char g_004b717c[];
extern const char g_004b7190[];
extern const char g_004b71a4[];
extern const char g_004b71c8[];
extern const char g_004b71d4[];
extern const char g_004b71f0[];
extern const char g_004b720c[];
extern const char g_004b722c[];
extern const char g_004b7230[];
extern const char g_004b7238[];
extern const char g_004b7254[];
extern const char g_004b7274[];

extern int __cdecl fn_45b2b0(int a1, int a2);
extern void __fastcall fn_4624f0(Obj4624f0 *self, int *outX, int *outY);
extern int __fastcall fn_462720(void *a, void *b);
extern void __fastcall fn_46c6b0(void);
extern const char *__fastcall fn_471770(int code);

int __fastcall t_462f00(Obj4624f0 *src, Obj4624f0 *dst, Rect4 *srcRect,
                       Rect4 *dstRect, unsigned int flags)
{
    Obj4624f0 *dstLocal;
    State34 *dstP34;
    State34 *srcP34;
    Obj4624f0 *srcLocal;
    int srcOy;
    int dstOx;
    int dstOy;
    int srcOx;
    Rect4 dr;
    Rect4 sr;
    char tmp[0x800];
    char errBuf[0x800];

    dstLocal = dst;
    srcLocal = src;
    srcP34 = src->p34;
    dstP34 = dst->p34;

    if (src->field_20 == 1) {
        fn_45b2b0(8, (int)g_004b7274);
        return 0;
    }
    if (dst->field_20 == 1) {
        fn_45b2b0(8, (int)g_004b7254);
        return 0;
    }

    fn_4624f0(dstLocal, &dstOx, &dstOy);
    dr.left = dstRect->left + dstOx;
    dr.top = dstRect->top + dstOy;
    dr.right = dstRect->right + dstOx + 1;
    dr.bottom = dstRect->bottom + dstOy + 1;

    fn_4624f0(srcLocal, &srcOx, &srcOy);
    sr.left = srcRect->left + srcOx;
    sr.top = srcRect->top + srcOy;
    sr.right = srcRect->right + srcOx + 1;
    sr.bottom = srcRect->bottom + srcOy + 1;

    for (;;) {
        int hr;
        int fast;
        SurfaceObj *dstSurf;
        SurfaceObj *srcSurf;

        dstSurf = dstLocal->field_14;
        srcSurf = srcLocal->field_14;
        if (srcP34->field_564 == 0x100 || dstP34->field_564 == 0x100 ||
            (flags & 4) != 0 || srcLocal->field_10 == 8 || dstLocal->field_10 == 8 ||
            dstP34->field_568 != 0) {
            fast = 0;
            hr = dstSurf->vtbl->Blt(dstSurf, &dr, srcSurf, &sr,
                                   ((flags & 1) | 0x200) << 15, 0);
        } else {
            fast = 1;
            hr = dstSurf->vtbl->BltFast(dstSurf, dr.left, dr.top, srcSurf, &sr,
                                       (flags & 1) | 0x10);
        }

        switch (hr) {
        case 0x887601ae:
            fn_46c6b0();
            continue;
        case 0x887601c2:
            if (fn_462720(srcLocal, dstLocal) == 0) {
                return 1;
            }
            continue;
        case 0x80004001:
            return 0;
        case 0:
            return 1;
        }
        if (hr == 0x88760096) {
            memcpy(errBuf, g_004b7238, 27);
            if (fast) {
                strcat(errBuf, g_004b7230);
            }
            strcat(errBuf, g_004b722c);
            sprintf(tmp, g_004b720c, srcLocal->field_2c, dstLocal->field_2c);
            strcat(errBuf, tmp);
            sprintf(tmp, g_004b71f0, sr.left, sr.top, sr.right, sr.bottom);
            strcat(errBuf, tmp);
            sprintf(tmp, g_004b71d4, dr.left, dr.top, dr.right, dr.bottom);
            strcat(errBuf, tmp);
            sprintf(tmp, g_004b71c8, flags);
            strcat(errBuf, tmp);
            sprintf(tmp, g_004b71a4, srcOx, srcOy, dstOx, dstOy);
            strcat(errBuf, tmp);
            sprintf(tmp, g_004b7190, srcP34->field_564, dstP34->field_564);
            strcat(errBuf, tmp);
            sprintf(tmp, g_004b717c, srcLocal->field_10, dstLocal->field_10);
            strcat(errBuf, tmp);
        } else {
            sprintf(errBuf, g_004b716c, fn_471770(hr));
        }
        fn_45b2b0(8, (int)errBuf);
        return 1;
    }
}
