/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004620c0..0x00462200 (TU 27, 307 B code / 320 B span).
 * - Semantics: Queries tile/cell data either from the direct TileBlock table
 *   (when g_005e8edc == 1) or via the active Scene grid & Interface vtable.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stdio.h>

typedef struct InterfaceVtbl {
    int (__fastcall *method0)(struct Interface *self, void *edx_unused);
    int (__fastcall *method1)(struct Interface *self, void *edx_unused, int arg);
} InterfaceVtbl;

typedef struct Interface {
    InterfaceVtbl *vtbl;
} Interface;

typedef struct Cell {
    int x;
    int y;
    int pad08[2];
    int z;
    int pad14;
    Interface *iface;
} Cell;

typedef struct Grid {
    Cell *cells[17];
    int index[16];
} Grid;

typedef struct Scene {
    Grid grids[300];
    int pad0;
    int table[1];
} Scene;

typedef struct WorldSlot {
    int field0;
    int field4;
    Scene *scene;
} WorldSlot;

typedef struct World {
    WorldSlot slots[1];
} World;

typedef struct TileMap_462090 {
    unsigned char pad[0x8010];
    unsigned char bits[64][8];
} TileMap_462090;

typedef struct TileBlock {
    int pad0[2];
    int tiles[8192];
    int loaded;
    int pad1[17];
    int alt[8192];
    int pad2;
} TileBlock;

extern int g_005e8edc;
extern TileBlock *g_005db3f0;
extern World *g_004c6584;
extern const char g_004b6e84[];

extern int __cdecl fn_45b2b0(int a1, int a2, ...);
extern int __fastcall fn_462090(int y, int x, TileMap_462090 *map, unsigned char mask);

int __fastcall t_4620c0(int b, int a, int *px, int *py, int *pz, int arg6)
{
    if (g_005e8edc == 1) {
        int cell;
        int idx;
        TileBlock *tb;

        cell = a & 0x1fff;
        idx = b & 0x1f;
        if (a >= 0x2000)
            fn_45b2b0(0, (int)g_004b6e84);
        tb = &g_005db3f0[idx];
        if (tb->loaded) {
            if (fn_462090(*px, *py, (TileMap_462090 *)tb, 1)) {
                return g_005db3f0[idx].alt[cell];
            }
        }
        *pz = 0xff;
        return g_005db3f0[idx].tiles[cell];
    } else {
        Scene *scene;
        Grid *grid;
        Cell *c;
        int gid;
        int i;

        scene = g_004c6584->slots[b & 0x1f].scene;
        if (scene == 0)
            return 0;
        gid = scene->table[a];
        if (gid == -1)
            return 0;
        grid = &scene->grids[gid];
        i = grid->index[(*py >> 6) + (*px >> 6) * 4];
        if (i == -1)
            c = 0;
        else
            c = grid->cells[i];
        if (c == 0)
            return -1;
        {
            InterfaceVtbl *vtbl;
            int ret;
            vtbl = c->iface->vtbl;
            ret = vtbl->method1(c->iface, vtbl, arg6);
            *px = c->x;
            *py = c->y;
            *pz = c->z;
            return ret;
        }
    }
}
