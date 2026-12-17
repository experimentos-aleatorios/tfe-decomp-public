/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00478e30..0x00478f10 (TU 31, 212 B code / 224 B span).
 * - Semantics: Queries active Scene grid cell at (*p1, *p2), invokes cell->obj
 *   vtable method 1, and retries cell lookup if the first call returns <= 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Obj {
    void **vt;
} Obj;

typedef struct Item {
    int x;
    int y;
    int pad8[2];
    int type;
    int pad14;
    Obj *obj;
} Item;

typedef struct GridEntry {
    Item *items[17];
    int grid[16];
} GridEntry;

typedef struct Scene {
    GridEntry grids[300];
    int pad0;
    int table[1];
} Scene;

typedef struct WorldSlot {
    int pad0;
    int pad4;
    Scene *scene;
} WorldSlot;

typedef struct World {
    WorldSlot slots[32];
} World;

typedef int (__fastcall *VMethod)(void *self, float arg);

extern World *g_004c6584;

int __fastcall t_478e30(int a, int b, int *p1, int *p2, int *p3, int arg4)
{
    Scene *scene;
    int idx;
    GridEntry *entry;
    int gx;
    int gy;
    int cell;
    Item *item;
    int ret;

    scene = g_004c6584->slots[a & 0x1f].scene;
    if (!scene) {
        return 0;
    }

    idx = scene->table[b];
    if (idx == -1) {
        return 0;
    }

    gx = *p1 >> 6;
    entry = &scene->grids[idx];
    gy = *p2 >> 6;
    cell = entry->grid[gx * 4 + gy];
    item = (cell == -1) ? 0 : entry->items[cell];

    if (!item) {
        ret = -1;
    } else {
        VMethod m = (VMethod)item->obj->vt[1];
        ret = m(item->obj, *(float *)&arg4);
        *p1 = item->x;
        *p2 = item->y;
        *p3 = item->type;
    }

    if (ret <= 0) {
        gx = *p1 >> 6;
        gy = *p2 >> 6;
        cell = entry->grid[gx * 4 + gy];
        item = (cell == -1) ? 0 : entry->items[cell];
        if (item) {
            VMethod m2 = (VMethod)item->obj->vt[1];
            m2(item->obj, *(float *)&arg4);
            *p1 = item->x;
            *p2 = item->y;
            *p3 = item->type;
        }
        return 0;
    }

    return ret;
}
