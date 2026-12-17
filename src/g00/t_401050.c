/*
 * probes/r_401050/READABLE.c -- Clean C reconstruction of 0x00401050 (331 B code / 336 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401050..0x004011a0 (TU 0, GAME region).
 * - Semantics: Emits a grid of 32x32 PS1-style POLY_FT4 tiles covering r1->w x r1->h
 *   from texture coordinates starting at (r2->x, r2->y). Uses r2->h as CLUT and
 *   r2->w (or r2->w + 1 when u >= 0x100) as tpage, applies brightness
 *   (g_004b5c58->lum + 0x80) to r0/g0/b0, initializes each primitive via fn_457100,
 *   and inserts it into the ordering table via fn_454d20(ot, poly++).
 * - Globals: extern State4b5c58 *g_004b5c58.
 * - Callees: fn_457100, fn_454d20.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 336/336 B span, 0 differing bytes, relocs=3, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Rect16 {
    short x;
    short y;
    short w;
    short h;
} Rect16;

typedef struct PolyFT4 {
    unsigned int tag;   /* +0x00 */
    u8 r0;              /* +0x04 */
    u8 g0;              /* +0x05 */
    u8 b0;              /* +0x06 */
    u8 code;            /* +0x07 */
    short x0;           /* +0x08 */
    short y0;           /* +0x0a */
    u8 u0;              /* +0x0c */
    u8 v0;              /* +0x0d */
    u16 clut;           /* +0x0e */
    short x1;           /* +0x10 */
    short y1;           /* +0x12 */
    u8 u1;              /* +0x14 */
    u8 v1;              /* +0x15 */
    u16 tpage;          /* +0x16 */
    short x2;           /* +0x18 */
    short y2;           /* +0x1a */
    u8 u2;              /* +0x1c */
    u8 v2;              /* +0x1d */
    u16 pad1e;          /* +0x1e */
    short x3;           /* +0x20 */
    short y3;           /* +0x22 */
    u8 u3;              /* +0x24 */
    u8 v3;              /* +0x25 */
    u16 pad26;          /* +0x26 */
} PolyFT4; /* sizeof == 0x28 */

typedef struct State4b5c58 {
    u8 pad0[0x15];
    u8 lum;             /* +0x15 */
} State4b5c58;

extern State4b5c58 *g_004b5c58;

extern void __fastcall fn_457100(PolyFT4 *p);
extern void __fastcall fn_454d20(void *ot, PolyFT4 *p);

void __fastcall t_401050(PolyFT4 *poly, void *ot, Rect16 *r1, Rect16 *r2)
{
    int nx = r1->w / 32;
    int ny = r1->h / 32;
    int y = r1->y;
    int v = r2->y;
    int iy;

    for (iy = 0; iy < ny; iy++) {
        int x = r1->x;
        int u = r2->x;
        int ix;

        for (ix = 0; ix < nx; ix++) {
            u8 lum;
            u8 v1 = (u8)(v + 31);
            u8 u1 = (u8)(u + 31);
            poly->u0 = (u8)u;
            poly->v0 = (u8)v;
            poly->u1 = u1;
            poly->v1 = (u8)v;
            poly->u2 = (u8)u;
            poly->v2 = v1;
            poly->u3 = u1;
            poly->v3 = v1;
            poly->x0 = (short)x;
            poly->y0 = (short)y;
            poly->x1 = (short)(x + 32);
            poly->y1 = (short)y;
            poly->x2 = (short)x;
            poly->y2 = (short)(y + 32);
            poly->x3 = (short)(x + 32);
            poly->y3 = (short)(y + 32);
            poly->clut = (u16)r2->h;
            if (u >= 0x100) {
                poly->tpage = (u16)(r2->w + 1);
            } else {
                poly->tpage = (u16)r2->w;
            }
            lum = (u8)(g_004b5c58->lum + 0x80);
            poly->b0 = lum;
            poly->g0 = lum;
            poly->r0 = lum;
            fn_457100(poly);
            fn_454d20(ot, poly++);
            x += 32;
            u += 32;
        }
        y += 32;
        v += 32;
    }
}
