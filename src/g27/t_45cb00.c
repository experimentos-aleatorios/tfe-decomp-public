/*
 * probes/r_45cb00/cand.c -- Clean C reconstruction of 0x0045cb00 (309 B code / 320 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045cb00..0x0045cc35 (TU 27, GAME).
 * - Semantics: Draw/blit helper. If a hook global (g_004b69cc) is set, forwards to
 *   g_00546b1c or returns. Otherwise ensures a "KALISTO_BMAP" surface is loaded/cached
 *   in g_00546b2c (creating it via fn_45d660/fn_45d6d0/fn_46b070/fn_45d840/fn_473120,
 *   or falling back to fn_4749e0/fn_45e470 when not found), then blits via fn_45e1f0.
 * - __fastcall (2 reg args + 2 stack args), ret $8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Bitmap {
    unsigned char pad0[4];
    int w;          /* +4 */
    int h;          /* +8 */
    unsigned char padC[12];
    void *field_18; /* +0x18 */
} Bitmap;

typedef struct Rect {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct Surface {
    unsigned char pad0[4];
    int field_4;
    int field_8;
    unsigned char padC[12];
    int field_18;
    int field_1c;
    unsigned char pad20[12];
    int field_2c;
} Surface;

extern int g_004b69cc;
extern int (__fastcall *g_00546b1c)(void *, void *, int, int);
extern void *g_00546b2c;
extern const char g_004b69d0[]; /* "KALISTO_BMAP" */
extern int g_004b6ae0;
extern Surface *g_00a86160;

extern Bitmap *__fastcall fn_45d660(const char *name, int param);
extern Surface *__fastcall fn_45d6d0(void *s, int a, int b, int c, int flags);
extern void __fastcall fn_46b070(Bitmap *src, void *dst, Rect *dstRect, Rect *srcRect, int flag);
extern void __fastcall fn_45d840(Bitmap *bmp);
extern void __fastcall fn_473120(void *p);
extern void *__fastcall fn_4749e0(int a, int b, int c, int d, int e);
extern void __fastcall fn_45e470(Surface *s, void *a1, void *a2, int a3, int a4, void *a5);
extern void __fastcall fn_45e1f0(void *dst, Surface *s, void *a1, void *a2, int a3, int a4, void *a5, void *a6, int a7);

void __fastcall t_45cb00(void *a, void *b, int c, int d)
{
    Rect srcRect;
    Rect dstRect;
    Bitmap *bmp;
    Surface *surface;

    if (g_004b69cc != 0) {
        if (g_00546b1c == 0) {
            return;
        }
        g_00546b1c(a, b, c, d);
        return;
    }

    if (g_00546b2c == 0) {
        bmp = fn_45d660(g_004b69d0, g_004b6ae0);
        if (bmp == 0) {
            void *r;

            r = fn_4749e0(g_00a86160->field_2c, g_00a86160->field_18, 0, 0x31, 0x39);
            fn_45e470(g_00a86160, a, b, c, d, r);
            return;
        }

        srcRect.left = 0;
        srcRect.top = 0;
        srcRect.right = bmp->w - 1;
        srcRect.bottom = bmp->h - 1;

        surface = fn_45d6d0(&g_00a86160, g_00a86160->field_4, g_00a86160->field_8,
                            g_00a86160->field_1c, 8);
        g_00546b2c = surface;

        dstRect.left = 0;
        dstRect.top = 0;
        dstRect.right = surface->field_4 - 1;
        dstRect.bottom = surface->field_8 - 1;

        fn_46b070(bmp, surface, &srcRect, &dstRect, 0);
        fn_45d840(bmp);
        fn_473120(bmp->field_18);
    }

    fn_45e1f0(g_00546b2c, g_00a86160, a, b, c, d, a, b, 0);
}
