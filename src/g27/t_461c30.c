#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00461c30..0x0046208f (1120 B, TU 27, GAME).
 * Compiler: MSVC 5.0 SP3 /nologo /Gr /O2 /c, __fastcall.
 * Texture-page preparation: validates the tile index, resolves the palette
 * entry, lazily creates page surfaces, then either blits a tile range or
 * uploads the palette.  ecx=page, edx=index, 9 stack args (ret 0x24).
 * g_005db3f0 is an array of TileBlock (sizeof == 0x10054).
 */

typedef struct TextureEntry { void *texture; int unknown; } TextureEntry;

typedef struct TileBlock {
    int state;
    int handle;
    int tiles[8192];
    int flag;
    int mainHandle;
    unsigned char pad1[0x40];
    int subHandles[0x2000];
    void *data;
} TileBlock;

extern TileBlock *g_005db3f0;

extern int __cdecl fn_45b2b0(int a1, const char *fmt, ...);
extern int __fastcall fn_4614c0(int id);
extern int __fastcall fn_461540(int index);
extern void __fastcall fn_461810(int x0, int y0, int x1, int y1, unsigned char *grid, unsigned char flag);
extern void __fastcall fn_461880(int page, int idx, int x0, int y0, int x1, int y1, int mode);
extern int __fastcall fn_462090(int y, int x, void *map, unsigned char mask);
extern int __fastcall fn_465ab0(void *self, void *src);
extern int __fastcall fn_465d40(void *self, int handle);
extern int __fastcall fn_465ee0(void *owner, void *key, unsigned int colorKey);
extern int __fastcall fn_465f50(void *obj, int key, void *pal);

extern TextureEntry g_004c6920[];
extern int g_004d0560[];
extern char g_005e96e8[];
extern int g_005e9dc8;
extern int g_005e8ed8;
extern const char g_004b6e40[];
extern const char g_004b6e54[];
extern const char g_004b6e84[];

int __fastcall t_461c30(int page, int index, int doClip,
                       int x0, int y0, int x1, int y1,
                       int x2, int y2, int clipX, int clipY)
{
    int pageSel;
    int idxSel;
    int cx, cy;
    int state;
    int flag20 = 0;
    int cond = 0;
    int flag2c = 0;
    TextureEntry *te;
    int *tex;
    int palette;
    int handle, surf;
    int xmin, xmax, ymin, ymax;
    int mode;

    if (index >= 0x2000)
        fn_45b2b0(0, g_004b6e84);

    idxSel = index & 0x1fff;
    pageSel = page & 0x1f;
    state = g_005db3f0[pageSel].state;
    if (state == 0)
        fn_45b2b0(0, g_004b6e54);

    cx = (x0 + x1 + x2) / 3;
    cy = (y0 + y1 + y2) / 3;

    if (g_005db3f0[pageSel].flag &&
        fn_462090(cx, cy, &g_005db3f0[pageSel], 1) != 0) {
        if (g_005db3f0[pageSel].subHandles[idxSel] != 0)
            goto ret1;
        te = (g_004d0560[index] == -1) ? 0 : &g_004c6920[g_004d0560[index]];
        tex = (int *)te->texture;
        palette = tex[0];
        if (palette == 0)
            goto fail;
        if (g_005db3f0[pageSel].mainHandle == 0) {
            surf = fn_465ab0(g_005e96e8, (void *)state);
            if (surf == 0)
                fn_45b2b0(0, g_004b6e40);
            g_005db3f0[pageSel].mainHandle = surf;
            fn_465ee0(g_005e96e8, (void *)g_005db3f0[pageSel].mainHandle, 0);
        }
        handle = fn_465d40(g_005e96e8, g_005db3f0[pageSel].mainHandle);
        fn_465f50(g_005e96e8, handle, (void *)palette);
        if (tex[1] != 0)
            fn_465ee0(g_005e96e8, (void *)handle, 0);
        g_005db3f0[pageSel].subHandles[idxSel] = handle;
        g_005e8ed8++;
        return 1;
    }

    if (g_005db3f0[pageSel].tiles[idxSel])
        goto fail;

    te = (g_004d0560[index] == -1) ? 0 : &g_004c6920[g_004d0560[index]];
    tex = (int *)te->texture;
    palette = tex[0];
    if (palette != 0) {

    if (doClip != 0) {
        mode = (page >> 5) & 3;
        if (mode == 1 || mode == 3) {
            if (!g_005e9dc8)
                cond = 1;
        }
        if (cond || mode == 2) {
            if (fn_462090(cx, cy, &g_005db3f0[pageSel], 2) == 0) {
                fn_4614c0(pageSel);
                fn_461540(pageSel);

                xmin = x0;
                if (x1 < xmin) xmin = x1;
                if (x2 < xmin) xmin = x2;
                if (clipX != -1 && clipX < xmin) xmin = clipX;
                xmax = x0;
                if (x1 > xmin) xmax = x1;
                if (x2 > xmin) xmax = x2;
                if (clipX != -1 && clipX > xmin) xmax = clipX;

                ymin = y0;
                if (y1 < ymin) ymin = y1;
                if (y2 < ymin) ymin = y2;
                if (clipY != -1 && clipY < ymin) ymin = clipY;
                ymax = y0;
                if (y1 > ymin) ymax = y1;
                if (y2 > ymin) ymax = y2;
                if (clipY != -1 && clipY > ymin) ymax = clipY;

                fn_461880(pageSel, idxSel, xmin, ymin, xmax - 1, ymax - 1,
                          (flag2c = (mode == 2) ? 1 : flag2c));
                fn_461810(cx, cy, xmax - xmin, ymax - ymin,
                          (unsigned char *)&g_005db3f0[pageSel], 2);
            }
            flag20 = 1;
        }
    }

    if (!g_005db3f0[pageSel].handle) {
        surf = fn_465ab0(g_005e96e8, (void *)state);
        if (surf == 0)
            fn_45b2b0(0, g_004b6e40);
        g_005db3f0[pageSel].handle = surf;
        fn_465ee0(g_005e96e8, (void *)g_005db3f0[pageSel].handle, 0);
    }
    handle = fn_465d40(g_005e96e8, g_005db3f0[pageSel].handle);
    fn_465f50(g_005e96e8, handle, (void *)palette);
    if (tex[1] != 0 || flag20 != 0)
        fn_465ee0(g_005e96e8, (void *)handle, 0);
    g_005db3f0[pageSel].tiles[idxSel] = handle;
    g_005e8ed8++;
ret1:
    return 1;
    }
fail:
    return 0;
}
