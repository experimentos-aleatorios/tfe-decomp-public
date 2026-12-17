/*
 * probes/r_4633f0/READABLE.c -- Clean C reconstruction of 0x004633f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004633f0..0x00463500 (258 B code / 272 B span, TU 28, GAME).
 * - Semantics: Color-fill Blt wrapper ("FillRect"). Rejects self->field_10 > 8.
 *   Queries surface origin via fn_4624f0(self, &outX, &outY), builds RECT
 *   [outX+x, outY+y, outX+x2+1, outY+y2+1], zeroes a 100-byte DDBLTFX struct
 *   with dwSize=0x64 and dwFillColor=color, and loops calling surface->vtbl->Blt
 *   with DDBLT_WAIT|DDBLT_COLORFILL (0x01000400). Handles DD_OK (returns 1),
 *   DDERR_SURFACELOST (0x887601C2 -> restores via fn_462720(self, 0), retrying
 *   if nonzero else returning 1), and benign/invalid cases (0x80070057,
 *   0x887601AE, 0x8876023F -> returns 0); other HRESULTs log via fn_45b2b0(8,
 *   " : FillRect (%s)", fn_471770(hr)) and return 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 272/272 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

#include <string.h>

typedef struct tagRECT {
    long left;
    long top;
    long right;
    long bottom;
} RECT;

typedef struct tagDDBLTFX {
    unsigned long dwSize;
    unsigned long pad[19];
    unsigned long dwFillColor;
    unsigned long pad2[4];
} DDBLTFX;

typedef long (__stdcall *BltFn)(void *self, RECT *lpDestRect, void *lpDDSrcSurface,
                                RECT *lpSrcRect, unsigned long dwFlags, DDBLTFX *lpDDBltFx);

typedef struct SurfaceVtbl {
    void *slot[5];
    BltFn Blt;               /* +0x14 */
} SurfaceVtbl;

typedef struct Surface {
    SurfaceVtbl *vtbl;
} Surface;

typedef struct Obj4633f0 {
    unsigned char pad00[0x10];
    unsigned int field_10;   /* +0x10 */
    Surface *surface;        /* +0x14 */
} Obj4633f0;

extern void __fastcall fn_4624f0(Obj4633f0 *self, int *outX, int *outY);
extern int __fastcall fn_462720(void *a, void *b);
extern const char *__fastcall fn_471770(long hr);
extern int __cdecl fn_45b2b0(int level, const char *fmt, ...);

extern const char g_004b7290[];

int __fastcall t_4633f0(Obj4633f0 *self, int x, int y, int x2, int y2, unsigned long color)
{
    int outX;
    int outY;
    RECT rc;
    DDBLTFX bltfx;
    long hr;

    if (self->field_10 <= 8) {
        fn_4624f0(self, &outX, &outY);

        rc.left = outX + x;
        rc.top = outY + y;
        rc.right = outX + x2 + 1;
        rc.bottom = outY + y2 + 1;

        memset(&bltfx, 0, sizeof(bltfx));
        bltfx.dwSize = sizeof(bltfx);
        bltfx.dwFillColor = color;

        while (1) {
            hr = self->surface->vtbl->Blt(self->surface, &rc, 0, 0, 0x01000400, &bltfx);
            switch (hr) {
            case (long)0x80070057:
            case (long)0x887601AE:
            case (long)0x8876023F:
                return 0;
            case (long)0x887601C2:
                if (fn_462720(self, 0) != 0) {
                    continue;
                }
                return 1;
            case 0:
                return 1;
            default:
                fn_45b2b0(8, g_004b7290, fn_471770(hr));
                return 0;
            }
        }
    }
    return 0;
}
