#include <stdio.h>
/*
 * probes/r_459d50/cand.c -- Clean C reconstruction of 0x00459d50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459d50..0x00459e10 (179 B, TU 26, GAME).
 * - Semantics: for each entry in g_00546540[0..g_00546940), call fn_459e10
 *   and store result in g_00546140. Then scan g_00545970[0..g_00546944)
 *   groups (stride 0x14): if all referenced g_00546140 slots are nonzero,
 *   clear them and OR the group's two mask bytes into the two output bytes.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 */

extern int g_00546940;
extern int g_00546944;
extern int g_00546540[];
extern int g_00546140[];
extern int __fastcall fn_459e10(int arg);

typedef struct Group45974 {
    int count;
    signed char ids[12];
} Group45974; /* sizeof == 0x10 */

typedef struct Entry45970 {
    unsigned char mask0;
    unsigned char mask1;
    unsigned char pad[2];
    Group45974 group;
} Entry45970; /* sizeof == 0x14 */

extern Entry45970 g_00545970[];

void __fastcall t_459d50(unsigned char *out0, unsigned char *out1)
{
    int i;
    int j;
    int k;
    int n;
    unsigned char *p0;
    unsigned char *p1;
    unsigned char **pp0;
    unsigned char **pp1;

    p0 = out0;
    p1 = out1;
    pp0 = &p0;
    pp1 = &p1;

    n = g_00546940;
    for (i = 0; i < n; i++) {
        g_00546140[i] = fn_459e10(g_00546540[i]);
        n = g_00546940;
    }

    n = g_00546944;
    for (j = 0; j < n; j++) {
        int found;

        found = 1;
        for (k = 0; k < g_00545970[j].group.count; k++) {
            if (g_00546140[(int)g_00545970[j].group.ids[k]] == 0) {
                found = 0;
                break;
            }
        }
        if (found) {
            for (k = 0; k < g_00545970[j].group.count; k++) {
                g_00546140[(int)g_00545970[j].group.ids[k]] = 0;
            }
            *(*pp0) |= g_00545970[j].mask0;
            *(*pp1) |= g_00545970[j].mask1;
        }
        n = g_00546944;
    }
}
