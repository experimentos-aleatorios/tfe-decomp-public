#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
/*
 * probes/r_40f050/cand.c -- Clean C reconstruction of 0x0040f050
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040f050 (TU 0, 172 B code / 176 B span)
 * - Semantics: Gates a height-delta adjustment on flags in obj+0x248/0x294
 *   and an AnimInfo table lookup indexed by obj+0x2BC. When allowed, applies
 *   old - (old + arg + (field_2B6<<4)) / 3 to obj+0x204; if unchanged, stores
 *   -(arg + (field_2B6<<4)).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj40f050 {
    unsigned char pad0[0x204];
    int field_204;
    unsigned char pad208[0x40];
    unsigned int field_248;
    unsigned char pad24c[0x48];
    unsigned int field_294;
    unsigned char pad298[0x1e];
    short field_2b6;
    unsigned char pad2b8[4];
    short field_2bc;
} Obj40f050;

extern unsigned int *g_00a2fa00;

void __fastcall t_40f050(Obj40f050 *obj, int arg)
{
    unsigned int flags;
    unsigned int mask;
    unsigned int *tbl;

    flags = obj->field_248;
    if ((flags & 0x800) == 0) {
        tbl = g_00a2fa00;
        mask = flags & 0x10000;
        if (mask == 0) {
            if ((tbl[obj->field_2bc * 9 + 1] & 0xC00000) == 0x400000) {
                goto do_adjust;
            }
        }
        if (mask != 0) {
            if ((tbl[obj->field_2bc * 9 + 1] & 0xC00000) == 0x800000) {
                goto do_adjust;
            }
        }
        return;
    do_adjust:
        if ((obj->field_294 & 0x1800) != 0) {
            return;
        }
        if ((flags & 0x20) != 0) {
            return;
        }
    }

    {
        int old;
        int adj;

        old = obj->field_204;
        adj = (int)obj->field_2b6 << 4;
        adj = adj + arg + obj->field_204;
        obj->field_204 = obj->field_204 - adj / 3;
        if (obj->field_204 == old) {
            adj = (int)obj->field_2b6 << 4;
            adj = adj + arg;
            obj->field_204 = -adj;
        }
    }
}
