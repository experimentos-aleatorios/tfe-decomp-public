/*
 * probes/r_40ef80/cand.c -- Clean C reconstruction of 0x0040ef80
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040ef80..0x0040f048 (200 B code, TU 0).
 * - Semantics: Clears field_21A. For an active object (field_304), skips
 *   special subtypes and otherwise subtracts one third of the wrapped
 *   height sum from field_204. For an inactive object, does the same when
 *   field_334 - field_32C is at most 500. If field_204 is unchanged, it
 *   becomes the negated unwrapped height sum.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct Ent40ef80 {
    unsigned char pad0[0x204];
    int field_204;
    unsigned char pad208[0x21A - 0x208];
    short field_21A;
    unsigned char pad21C[0x2B6 - 0x21C];
    short field_2B6;
    unsigned char pad2B8[0x304 - 0x2B8];
    unsigned char field_304;
    unsigned char field_305;
    unsigned char pad306[0x32C - 0x306];
    int field_32C;
    unsigned char pad330[0x334 - 0x330];
    int field_334;
} Ent40ef80;

void __fastcall t_40ef80(Ent40ef80 *ent, int delta)
{
    int old;
    unsigned char flag;

    flag = ent->field_304;
    old = ent->field_204;
    ent->field_21A = 0;

    if (flag != 0) {
        unsigned char sub;
        sub = ent->field_305;
        if (sub != 0x14 && sub != 0x1B && sub != 0x1C &&
            sub != 0x1D && sub != 0x0C && sub != 0x1A) {
            int adj;
            adj = (int)ent->field_2B6 << 4;
            adj = adj + delta + ent->field_204;
            ent->field_204 = ent->field_204 - adj / 3;
        }
    }

    if (flag == 0) {
        if (ent->field_334 - ent->field_32C <= 500) {
            int adj;
            adj = (int)ent->field_2B6 << 4;
            adj = adj + delta + ent->field_204;
            ent->field_204 = ent->field_204 - adj / 3;
        }
    }

    if (ent->field_204 == old) {
        int adj;
        adj = (int)ent->field_2B6 << 4;
        adj = adj + delta;
        ent->field_204 = -adj;
    }
}
