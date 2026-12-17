/*
 * probes/r_4627c0/READABLE.c
 *
 * MATCHED: 0x004627c0..0x00462a20 (596 B code / 608 B span, TU g27)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 24/24 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Merged 0xCC mid-instruction false-split (`0x004627c0..0x004628c6` + `0x004628c6..0x00462a20`,
 *   where `push 0x4b6fcc` had `0xcc` as its low immediate byte).
 * - Sections: `.text` only (two inline 5-entry switch jump tables `0x004629ec..0x004629ff` and
 *   `0x00462a00..0x00462a13`; no `.rdata`/`.data`/`.bss`).
 * - DirectDraw `IDirectDraw::CreateSurface` wrapper with recursive system-memory fallback
 *   (`case 4 -> t_4627c0(self, 8)`).
 * - Key breakthrough: `fn_472450(&pix, self->fmt_2c)` takes 2 `__fastcall` arguments (`ecx`, `edx`),
 *   which locked `mov edx, [esi+0x2c]; mov eax, edx; dec eax`, `lea edi, [ebx-4]`, and both jump tables.
 */

#include <stddef.h>

void * __cdecl memset(void *dst, int val, size_t count);
#pragma intrinsic(memset)

typedef struct IDirectDraw IDirectDraw;

typedef struct IDirectDrawVtbl {
    void *pad_00[6];
    int (__stdcall *CreateSurface)(IDirectDraw *self, void *desc, void **out, void *outer);
} IDirectDrawVtbl;

struct IDirectDraw {
    IDirectDrawVtbl *lpVtbl;
};

typedef struct DDOwner4627c0 {
    int pad_00;
    IDirectDraw *dd_04;
} DDOwner4627c0;

typedef struct Surface4627c0 Surface4627c0;

typedef struct Video4627c0 {
    Surface4627c0 *primary_00;
    unsigned char pad_04[0x574];
    DDOwner4627c0 *owner_578;
} Video4627c0;

struct Surface4627c0 {
    int pad_00;
    int width_04;
    int height_08;
    int pad_0c;
    int mem_type_10;
    int pad_14;
    int pad_18;
    int bpp_1c;
    unsigned char pad_20[0x0c];
    int fmt_2c;
    int pad_30;
    Video4627c0 *video_34;
};

typedef struct DDPixelFormat {
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwFourCC;
    unsigned int dwRGBBitCount;
    unsigned int dwRBitMask;
    unsigned int dwGBitMask;
    unsigned int dwBBitMask;
    unsigned int dwRGBAlphaBitMask;
} DDPixelFormat;

typedef struct DDSurfaceDesc {
    unsigned int dwSize;            /* +0x00 */
    unsigned int dwFlags;           /* +0x04 */
    unsigned int dwHeight;          /* +0x08 */
    unsigned int dwWidth;           /* +0x0c */
    unsigned char pad_10[0x38];     /* +0x10..0x47 */
    DDPixelFormat ddpf;             /* +0x48..0x67 */
    unsigned int dwCaps;            /* +0x68 */
} DDSurfaceDesc;

typedef struct PixInfo4627c0 {
    unsigned int pad_00[3];
    unsigned int r_mask;            /* +0x0c */
    unsigned int pad_10[2];
    unsigned int b_mask;            /* +0x18 */
    unsigned int pad_1c[2];
    unsigned int g_mask;            /* +0x24 */
    unsigned int pad_28[2];
    unsigned int a_mask;            /* +0x30 */
} PixInfo4627c0;

extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern const char * __fastcall fn_471770(int hr);
extern void __fastcall fn_472450(PixInfo4627c0 *pix, int fmt);

extern const char g_004b6f5c[];
extern const char g_004b6f7c[];
extern const char g_004b6fa0[];
extern const char g_004b6fcc[];

void * __fastcall t_4627c0(Surface4627c0 *self, int mem_type)
{
    void *pSurface;
    DDOwner4627c0 *owner;
    DDSurfaceDesc ddsd;
    PixInfo4627c0 pix;
    Video4627c0 *video;
    int hr;

    video = self->video_34;
    owner = video->owner_578;
    self->mem_type_10 = mem_type;

    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = 0x6c;
    ddsd.dwFlags = 0x1007;
    ddsd.dwWidth = self->width_04;
    ddsd.dwHeight = self->height_08;
    ddsd.ddpf.dwSize = 0x20;
    ddsd.ddpf.dwFlags = 0x40;

    switch (self->fmt_2c) {
    case 1:
        ddsd.ddpf.dwFlags = 0x48;
        ddsd.ddpf.dwRGBBitCount = 4;
        break;
    case 2:
        ddsd.ddpf.dwFlags = 0x60;
        ddsd.ddpf.dwRGBBitCount = 8;
        break;
    default:
        fn_472450(&pix, self->fmt_2c);
        ddsd.ddpf.dwRBitMask = pix.r_mask;
        ddsd.ddpf.dwGBitMask = pix.g_mask;
        ddsd.ddpf.dwBBitMask = pix.b_mask;
        ddsd.ddpf.dwRGBBitCount = self->bpp_1c;
        ddsd.ddpf.dwRGBAlphaBitMask = pix.a_mask;
        if (pix.a_mask != 0) {
            ddsd.ddpf.dwFlags |= 1;
        }
        break;
    }

    ddsd.dwCaps = (mem_type != 6) ? 0x2040 : 0;

    if (video->primary_00 != 0 && video->primary_00->fmt_2c != self->fmt_2c &&
        (mem_type == 4 || mem_type == 5)) {
        fn_45b2b0(0, g_004b6fcc);
    }

    switch (mem_type) {
    case 4:
        ddsd.dwCaps |= 0x4000;
        ddsd.dwFlags &= ~0x1000;
        break;
    case 5:
        ddsd.dwFlags &= ~0x1000;
        ddsd.dwCaps |= 0x10004000;
        break;
    case 8:
        ddsd.dwCaps |= 0x800;
        break;
    case 6:
        ddsd.dwCaps |= 0x1800;
        break;
    default:
        fn_45b2b0(8, g_004b6f5c);
        return 0;
    }

    hr = owner->dd_04->lpVtbl->CreateSurface(owner->dd_04, &ddsd, &pSurface, 0);
    switch (hr) {
    case 0:
        return pSurface;
    case (int)0x88760091:
    case (int)0x8876017c:
    case (int)0x88760233:
        switch (mem_type) {
        case 6:
        case 8:
            fn_45b2b0(8, g_004b6f7c, fn_471770(hr));
            return 0;
        case 4:
            return t_4627c0(self, 8);
        case 5:
            return 0;
        }
    default:
        fn_45b2b0(8, g_004b6fa0, fn_471770(hr));
        return 0;
    }
}
