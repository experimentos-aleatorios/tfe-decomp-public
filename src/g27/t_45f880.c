/* PORT NOTES: fastcall tile-layer walker.  Five args (x, y in ecx/edx;
   three on stack).  World slot holds a layer object; each 0x84-byte layer
   tests four corner cells and calls fn_45f6c0 for non-empty ones.
   The cell index is passed on the stack, so it is modelled as a
   one-field argument struct (MSVC passes aggregates on the stack). */

#include <stddef.h>

typedef struct CellArg {
    int index;
} CellArg;

typedef struct WorldSlot {
    char pad[8];
    void *obj;
} WorldSlot;

typedef struct World {
    WorldSlot slots[32];
} World;

extern void *g_005ea754;
extern int g_005e8edc;
extern World *g_004c6584;

extern int __fastcall fn_457590(int a, int b, int c, int d);
extern void __fastcall fn_45f6c0(void *self, CellArg index);

int __fastcall t_45f880(int x, int y, int a1, int a2, int a3)
{
    int x2;
    int count;
    int xBase;
    int idx;
    void *obj;
    CellArg ca;
    int mode;

    mode = *(int *)g_005ea754;
    if (mode == 1)
        return 0;
    if (mode == 2 && g_005e8edc == 1)
        return 0;

    idx = fn_457590(a3, 0, x, y);
    x &= 0x3f;
    y &= 0xff;
    xBase = x << 2;
    idx &= 0xffff;

    a1 += xBase;
    a1 -= 1;
    a3 = a1;
    x2 = a1;
    a1 = a2 + y - 1;
    a2 = a1;

    if (a3 > 0xff)
        a3 = 0xff;
    if (x2 > 0xff)
        x2 = 0xff;
    if (a1 > 0xff)
        a1 = 0xff;
    if (a2 > 0xff)
        a2 = 0xff;

    idx &= 0x1f;
    obj = g_004c6584->slots[idx].obj;
    if (obj == 0)
        return 0;

    count = *(int *)((char *)obj + 0x9ab0);
    if (count >= 0) {
        count++;
        do {
            int col;
            int row;
            int t;
            int cell;

            if (obj) {
                col = (xBase >> 6) * 4;
                row = y >> 6;

                t = (xBase >> 6) * 4 + (y >> 6);
                cell = *(int *)((char *)obj + t * 4 + 0x44);
                if (cell != -1) {
                    ca.index = cell;
                    fn_45f6c0(obj, ca);
                }

                t = (a3 >> 6) * 4 + (y >> 6);
                cell = *(int *)((char *)obj + t * 4 + 0x44);
                if (cell != -1) {
                    ca.index = cell;
                    fn_45f6c0(obj, ca);
                }

                t = (x2 >> 6) * 4 + (a1 >> 6);
                cell = *(int *)((char *)obj + t * 4 + 0x44);
                if (cell != -1) {
                    ca.index = cell;
                    fn_45f6c0(obj, ca);
                }

                t = (xBase >> 6) * 4 + (a2 >> 6);
                cell = *(int *)((char *)obj + t * 4 + 0x44);
                if (cell != -1) {
                    ca.index = cell;
                    fn_45f6c0(obj, ca);
                }
            }
            obj = (char *)obj + 0x84;
        } while (--count);
    }

    return 1;
}
