#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045f540 (201 B code, 208 B span incl. padding).
 * - Signature: void __fastcall t_45f540(TileMap *map, void *unused_edx,
 *             TileRect *rect); callee pops 4.
 * - Scans tile columns for a rectangle.  Resolved tiles are queried through
 *   their isDone vtable slot; a finished tile decrements the active count and
 *   clears all matching entries from the reference list.
 * - Globals: g_004b6bec, fn_45b2b0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

#include <stddef.h>

typedef struct TileRect {
    int left;
    int top;
    int right;
    int bottom;
} TileRect;

typedef struct TileVtbl TileVtbl;
struct TileVtbl {
    unsigned char pad[0x1c];
    int (__fastcall *isDone)(void *self);
};

typedef struct TileObj {
    TileVtbl *vtbl;
} TileObj;

typedef struct Tile {
    unsigned char pad[0x18];
    TileObj *obj;
} Tile;

typedef struct TileMap {
    int table[16];
    int active;
    int refs[4];
} TileMap;

extern char g_004b6bec[];
extern void __cdecl fn_45b2b0(int kind, char *text);

void __fastcall t_45f540(TileMap *map, void *unused_edx, TileRect *rect)
{
    int x;
    int y;

    (void)unused_edx;

    for (x = rect->left >> 6; x < ((rect->right + 1) >> 6); x++) {
        for (y = rect->top >> 6; y < ((rect->bottom + 1) >> 6); y++) {
            int column;

            column = x * 4 + 17;
            if (column != 13) {
                int ref;

                ref = map->table[column + y];
                if (ref != -1) {
                    if (map->table[ref] == 0) {
                        fn_45b2b0(0, g_004b6bec);
                    }
                    {
                        Tile *tile;

                        tile = (Tile *)map->table[ref];
                        if (tile->obj->vtbl->isDone(tile->obj)) {
                                    int i;
                                    int j;
                                    int *slot;

                                    map->active--;
                                    slot = map->refs;
                                    for (i = 0; i < 4; i++) {
                                        for (j = 0; j < 4; j++) {
                                            if (*slot == ref) {
                                                *slot = -1;
                                            }
                                            slot++;
                                        }
                                    }
                        }
                    }
                }
            }
        }
    }
}
