#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * src/g24/t_448a30.c -- Clean C reconstruction of 0x00448a30
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00448a30..0x00448af0 (TU 24, 190 B code / 192 B span).
 * - Semantics: Tests an input-binding entry g_004b5b50[index] (flags, mask1, mask2).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct InputBind {
    unsigned short flags;
    unsigned short mask1;
    unsigned short mask2;
} InputBind;

extern InputBind g_004b5b50[];
extern unsigned int g_004c64bc;
extern unsigned int g_004c64c0;

int __fastcall t_448a30(int index)
{
    int pressed;

    if ((g_004c64c0 & g_004b5b50[index].mask1) == g_004b5b50[index].mask1
        && (g_004c64c0 & g_004b5b50[index].mask2) == 0)
        pressed = 1;
    else
        pressed = 0;

    if ((g_004b5b50[index].flags & 1) && pressed) {
        int prevPressed;
        prevPressed = ((g_004c64bc & g_004b5b50[index].mask1) == g_004b5b50[index].mask1
            && (g_004c64bc & g_004b5b50[index].mask2) == 0);
        if (prevPressed)
            return 0;
    }

    if ((g_004b5b50[index].flags & 2) && !pressed) {
        int prevPressed;
        prevPressed = ((g_004c64bc & g_004b5b50[index].mask1) == g_004b5b50[index].mask1
            && (g_004c64bc & g_004b5b50[index].mask2) == 0);
        if (prevPressed)
            g_004c64bc = g_004c64c0;
    }

    if ((g_004b5b50[index].flags & 4) && pressed) {
        g_004c64c0 = g_004c64c0 & ~g_004b5b50[index].mask1;
    }

    return pressed;
}
