/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466a20..0x00466bb0 (386 B code / 400 B span, TU 28, GAME).
 * - Semantics: Flushes g_0069e260 cached D3D draw entries in g_0068f618 via
 *   IDirect3DDevice2 SetRenderState (vt[23]) and DrawPrimitive (vt[29]).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Blk32 {
    unsigned char b[32];
} Blk32;

typedef struct Dev {
    void **vt;
} Dev;

extern Dev *g_005e9cd0;
extern int g_005e9dc0;
extern int g_005e9dc4;
extern int g_005e9dc8;
extern int g_005e9d90;
extern int g_005e8edc;
extern int g_00510570;
extern int g_0069e260;

typedef struct CacheEntry {
    int page;       /* 0x00 */
    int flags;      /* 0x04 */
    int pad;        /* 0x08  not used by this routine */
    int tpage;      /* 0x0c */
    int clut;       /* 0x10 */
} CacheEntry;       /* sizeof == 0x14 */

extern CacheEntry g_0068f618[];
extern Blk32 g_005f1618[];

typedef void (__stdcall *DevSetFn)(Dev *dev, int id, int value);
typedef void (__stdcall *DevDrawFn)(Dev *dev, int a, int b, Blk32 *blk,
                                    int arg, int c);

#define DEV_SET(id, value) \
    ((DevSetFn)(void *)g_005e9cd0->vt[23])(g_005e9cd0, (id), (value))
#define DEV_DRAW(a, b, blk, arg, c) \
    ((DevDrawFn)(void *)g_005e9cd0->vt[29])(g_005e9cd0, (a), (b), (blk), \
                                            (arg), (c))

void __fastcall t_466a20(void)
{
    int lastFlags = 0;
    int lastPage = 0;
    int i;

    for (i = 0; i < g_0069e260; i++) {
        CacheEntry *e = &g_0068f618[i];
        int tpage = e->tpage;
        int page = e->page;
        int flags = e->flags;
        int clut = e->clut;

        if (lastPage != page || lastFlags != flags) {
            int cur = page;

            if ((flags & 0x3e) == 0) {
                DEV_SET(0x15, 2);
                DEV_SET(0x13, g_005e9dc0);
                DEV_SET(0x14, g_005e9dc4);
            } else {
                if ((flags & 0x14) != 0 && g_005e9dc8 != 0) {
                    DEV_SET(0x13, 2);
                    DEV_SET(0x14, 2);
                } else {
                    DEV_SET(0x13, g_005e9dc0);
                    DEV_SET(0x14, g_005e9dc4);
                }
                if (g_005e8edc == 1)
                    DEV_SET(0x29, 1);
                DEV_SET(0x15, g_005e9d90);
            }

            if (cur == -1)
                cur = 0;
            DEV_SET(1, cur);
            lastPage = page;
            lastFlags = flags;
        }

        DEV_DRAW(6, 3, &g_005f1618[clut], tpage, 4);
        g_00510570++;
    }
}
