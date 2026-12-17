/*
 * PORT NOTES (r_477e50 / TU 31):
 * - Initializes and registers a 3DFX texture from a source surface/bitmap
 *   descriptor (`src`). Returns 0 if `src` is NULL.
 * - Maps `src->bpp` (8 -> 11, 16 -> 10, 0x4000 -> 12, default -> 10), calls
 *   `fn_4841e0` (`txInit3dfInfo`) to compute texture size and populate `info`,
 *   logs `"3DFX : txInit3dfInfo"` via `fn_45b2b0` if size is 0, allocates
 *   `tex_size + 0x14` bytes, locks/copies `width * height` pixels/unlocks,
 *   copies header fields via `fn_477f50`, inserts into `g_007a0844` cache via
 *   `fn_46fc00`, and prepends a 12-byte list node onto `g_007bce4c`.
 * - Note: `fn_46fc00` is called with 2 `__fastcall` args (`g_007a0844`, `dst`).
 */

#include <string.h>

typedef struct TexSrc477e50 {
    int width;
    int pitch;
    int height;
    void *pixels;
    char pad10[0x2c - 0x10];
    int bpp;
} TexSrc477e50;

typedef struct TxInfo477e50 {
    char pad0[0x08];
    int field8;
    int fieldC;
    int field10;
    int field14;
    char pad18[0x418 - 0x18];
    int field418;
    int field41C;
} TxInfo477e50;

typedef struct Dst477e50 {
    int field0;
    int field4;
    int field8;
    int fieldC;
    void *data;
} Dst477e50;

typedef struct Node477e50 {
    Dst477e50 *tex;
    int handle;
    struct Node477e50 *next;
} Node477e50;

extern int __cdecl fn_4841e0(TxInfo477e50 *info, int fmt, int *p4, int *p8, int a5, int a6);
extern void __cdecl fn_45b2b0(int level, const char *msg);
extern void *__fastcall fn_45ec00(unsigned int size);
extern void __fastcall fn_45e770(TexSrc477e50 *src);
extern void __fastcall fn_45e7e0(TexSrc477e50 *src);
extern void __fastcall fn_477f50(TxInfo477e50 *src, Dst477e50 *dst);
extern int __fastcall fn_46fc00(int cache, Dst477e50 *dst);

extern const char g_004bdf28[];
extern int g_007a0844;
extern Node477e50 *g_007bce4c;

int __fastcall t_477e50(TexSrc477e50 *src) {
    TxInfo477e50 info;
    int fmt;
    int tex_size;
    Dst477e50 *dst;
    int handle;
    Node477e50 *node;

    if (!src) {
        return 0;
    }

    memset(&info, 0, sizeof(info));

    switch (src->bpp) {
    case 8:
        fmt = 11;
        break;
    case 16:
        fmt = 10;
        break;
    case 0x4000:
        fmt = 12;
        break;
    default:
        fmt = 10;
        break;
    }

    tex_size = fn_4841e0(&info, fmt, &src->pitch, &src->height, 1, 0x1000);
    if (tex_size == 0) {
        fn_45b2b0(0, g_004bdf28);
    }

    dst = (Dst477e50 *)fn_45ec00(tex_size + 0x14);
    fn_45e770(src);
    memcpy((char *)dst + 0x14, src->pixels, src->width * src->height);
    fn_45e7e0(src);

    fn_477f50(&info, dst);
    dst->data = (char *)dst + 0x14;
    handle = fn_46fc00(g_007a0844, dst);

    node = (Node477e50 *)fn_45ec00(0x0c);
    node->handle = handle;
    node->tex = dst;
    node->next = g_007bce4c;
    g_007bce4c = node;

    return handle;
}
