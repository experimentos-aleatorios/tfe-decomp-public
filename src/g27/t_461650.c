#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * probes/r_461650/cand.c -- Clean C reconstruction of 0x00461650 (80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00461650..0x004616a0 (TU 27).
 * - Semantics: Iterates 32 slots (stride 0x10054) in a global table at
 *   g_005db3f0. For each active slot with a non-null object pointer at
 *   +0x10050, invokes the object's vtable method at +8 (destructor/release),
 *   then clears the pointer. After the loop, calls fn_45ee00(g) and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct SlotObj {
    void (__stdcall **vtable)(struct SlotObj *);
} SlotObj;

typedef struct TileBlock {
    int state;
    char pad[0x1004c];
    SlotObj *obj;
} TileBlock;

extern TileBlock *g_005db3f0;
extern void __fastcall fn_45ee00(void *self);

int __fastcall t_461650(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        TileBlock *b = &g_005db3f0[i];
        if (b->state == 0)
            continue;
        {
            SlotObj *obj = b->obj;
            if (obj == 0)
                continue;
            obj->vtable[2](obj);
            g_005db3f0[i].obj = 0;
        }
    }
    fn_45ee00(g_005db3f0);
    return 1;
}
