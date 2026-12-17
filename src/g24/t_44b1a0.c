#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0044b1a0, TU 24, __fastcall, leaf.
 * Tests point against rotated bounding region. Returns 1 culled, 0 inside.
 */
typedef struct V { int x; int y; int z; } V;

extern short g_00a5c660;
extern short g_00a5c664;
extern int g_00a5c6f8;
extern int g_00a5c700;
extern int g_00a5c6f0;
extern int g_00a5c708;

int __fastcall t_44b1a0(V *p)
{
    int x, z, a, b, ax, az, v;

    x = p->x;
    z = p->z;
    a = -(x >> 8);
    b = z >> 8;
    ax = abs(a + (int)g_00a5c660);
    az = abs(b + (int)g_00a5c664);
    a = a + (int)g_00a5c660;
    b = b + (int)g_00a5c664;
    if (ax > 0x40 || az > 0x40) {
        a = -a;
        v = a * g_00a5c6f8 - b * g_00a5c6f0;
        if (v < 0) {
            v = -(v >> 8);
            if (v > 0x200) return 1;
        }
        v = a * g_00a5c708 - b * g_00a5c700;
        if (v > 0) {
            v &= 0xFFFFFF00;
            if (v > 0x20000) return 1;
        }
    }
    return 0;
}
