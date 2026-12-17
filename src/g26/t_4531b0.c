#include <windows.h>
#include <stdio.h>
/*
 * probes/r_4531b0/cand.c -- Clean C reconstruction of 0x004531b0 (203 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004531b0..0x0045327b (TU 26, GAME).
 * - Semantics: Copies entity X/Z into out vector, computes squared XZ distance
 *   (>>8 per component) to target, and sets/clears flag 0x08000000 on
 *   flags24c based on distance threshold and optional vertical angle check.
 *   Returns distSq when flag is set, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <stdlib.h>

typedef struct Vec3i {
    int x;
    int y;
    int z;
} Vec3i;

typedef struct Entity4531b0 {
    unsigned char pad0[0x200];
    int x;                  /* 0x200 */
    unsigned char pad204[4];
    int z;                  /* 0x208 */
    unsigned char pad20c[0x3c];
    int flags248;           /* 0x248 */
    int flags24c;           /* 0x24c */
    int flags250;           /* 0x250 */
    unsigned char pad254[0x62];
    short f2b6;             /* 0x2b6 */
} Entity4531b0;

int __fastcall t_4531b0(Entity4531b0 *ent, Vec3i *target, Vec3i *out, int arg4)
{
    int dx;
    int dz;
    int distSq;
    int flags24c;
    int flags250;
    int flagBit;
    int threshold;

    if (ent == 0) {
        return 0;
    }
    if ((ent->flags248 & 0x780000) != 0) {
        return 0;
    }

    out->x = ent->x;
    out->z = ent->z;

    dx = (target->x >> 8) - (out->x >> 8);
    dz = (target->z >> 8) - (out->z >> 8);
    flags24c = ent->flags24c;
    distSq = dx * dx + dz * dz;
    flags250 = ent->flags250;

    flagBit = flags24c & 0x08000000;
    threshold = (flagBit != 0) ? 0x1C2 : 0x12C;

    if ((flags250 & 0x02000000) &&
        (distSq <= threshold * threshold) &&
        (flagBit || (abs((int)ent->f2b6 - arg4) < 0x96))) {
        ent->flags24c = flags24c | 0x08000000;
        return distSq;
    }

    ent->flags24c = flags24c & 0xF7FFFFFF;
    return 0;
}
