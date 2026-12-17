/*
 * probes/r_477ae0/READABLE.c -- Clean C reconstruction of 0x00477ae0 (TU 31, GAME)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477ae0..0x00477b80 (149 B code / 160 B span).
 * - Export: int __fastcall t_477ae0(int slot, int key, int *out_x, int *out_y,
 *           int *out_z, int arg) -- __fastcall (ECX, EDX) + 4 stack args
 *           (ret $0x10).
 * - Semantics: Pick the world slot (slot & 0x1f) from g_004c6584, look up the
 *           cell index stored in tile->lookup[key] (-1 == miss), pick the 4x4
 *           sub-cell from (*out_x >> 6, *out_y >> 6), fetch that sub-cell's
 *           object pointer, and invoke the object's virtual method with arg.
 *           On success the object fields at +0x00/+0x04/+0x10 are copied into
 *           out_x/out_y/out_z and the virtual call's result is returned; every
 *           miss returns -1.
 * - Globals: g_004c6584 (World *, world/slot table).
 * - Structs: WorldSlot (12 B, tile at +0x08), Tile (cell table at +0x9ab4),
 *           Cell (17 object slots, 16 grid indices at +0x44), Obj (+0x18 -> Obj18),
 *           Obj18 -> ObjClass vtable (method at +0x04).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 149/149 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct ObjClass {
    void *reserved;                                                 /* +0x00 */
    int (__fastcall *method1)(void *self, struct ObjClass *owner, int arg); /* +0x04 */
} ObjClass;

typedef struct Obj18 {
    ObjClass *cls; /* +0x00 */
} Obj18;

typedef struct Obj {
    int value_00;          /* +0x00 */
    int value_04;          /* +0x04 */
    unsigned char pad08[8];
    int value_10;          /* +0x10 */
    unsigned char pad14[4];
    Obj18 *obj18;          /* +0x18 */
} Obj;

typedef struct Cell {
    Obj *objects[17]; /* +0x00 .. +0x40 */
    int grid[16];     /* +0x44 */
} Cell; /* 0x84 bytes */

typedef struct Tile {
    unsigned char pad00[0x9ab4];
    int lookup[1]; /* +0x9ab4: cell index per key (-1 == empty) */
} Tile;

typedef struct WorldSlot {
    void *pad00[2];
    Tile *tile; /* +0x08 */
} WorldSlot; /* 12 bytes: slots are 3 words apart */

typedef struct World {
    WorldSlot slots[1];
} World;

extern World *g_004c6584;

int __fastcall t_477ae0(int slot, int key, int *out_x, int *out_y, int *out_z, int arg)
{
    Tile *tile;
    int cellIdx;
    Cell *cell;
    int gridIdx;
    Obj *obj;
    int cx, cy;

    tile = g_004c6584->slots[slot & 0x1f].tile;
    if (tile == 0) {
        return -1;
    }

    cellIdx = tile->lookup[key];
    if (cellIdx == -1) {
        return -1;
    }

    cell = (Cell *)((char *)tile + cellIdx * (int)sizeof(Cell));
    cx = *out_x >> 6;
    cy = *out_y >> 6;
    gridIdx = cell->grid[cy + cx * 4];
    if (gridIdx == -1) {
        obj = 0;
    } else {
        obj = cell->objects[gridIdx];
    }

    if (obj == 0) {
        return -1;
    }

    {
        int result;
        result = obj->obj18->cls->method1(obj->obj18, obj->obj18->cls, arg);
        *out_x = obj->value_00;
        *out_y = obj->value_04;
        *out_z = obj->value_10;
        return result;
    }
}
