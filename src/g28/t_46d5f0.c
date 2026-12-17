#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * probes/r_46d5f0/cand.c -- Clean C reconstruction of 0x0046d5f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d5f0..0x0046d690 (TU 28, 154 B code / 160 B span)
 * - Semantics: Initializes a texture/surface grid. Sets up globals, allocates
 *   a buffer via fn_45d6d0, then loops over field_1c rows calling fn_45e1f0
 *   to blit/copy tiles, advancing x by field_8 and wrapping to next row by
 *   field_0c when x reaches field_8*field_10.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct TexGrid {
    void *field_0;          /* +0x00 */
    unsigned char pad4[4];  /* +0x04 */
    int field_8;            /* +0x08 */
    int field_0c;           /* +0x0C */
    int field_10;           /* +0x10 */
    unsigned char pad14[8]; /* +0x14 */
    int field_1c;           /* +0x1C */
} TexGrid;

extern TexGrid *g_00a8646c;
extern int g_00a84234;
extern TexGrid *g_00a83cfc;
extern int g_004b6ae0;
extern void *g_00a84488;
extern unsigned char g_00a86160[];

extern void * __fastcall fn_45d6d0(void *ecx, int edx, int a2, int a3, int a4);
extern void __fastcall fn_45e1f0(void *ecx, void *edx, int a2, int a3, int a4, int a5, int a6, int a7, int a8);

void __fastcall t_46d5f0(void)
{
    TexGrid *g;
    int i;
    int x;
    int y;

    g = g_00a8646c;
    g_00a84234 = 1;
    g_00a83cfc = g;
    g_00a84488 = fn_45d6d0(g_00a86160, g->field_8, g->field_1c * g->field_0c, 8, g_004b6ae0);

    g = g_00a83cfc;
    y = 0;
    x = 0;
    for (i = 0; i < g->field_1c; i++) {
        int v;
        int a4;
        int a5;
        v = i * g->field_0c;
        a5 = y + g->field_0c;
        a4 = x + g->field_8;
        fn_45e1f0(g->field_0, g_00a84488, x, y, a4, a5, 0, v, 0);
        g = g_00a83cfc;
        x += g->field_8;
        if (x >= g->field_8 * g->field_10) {
            x = 0;
            y += g->field_0c;
        }
    }
}
