#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * src/g25/t_44d7b0.c -- Clean C reconstruction of 0x0044d7b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d7b0..0x0044d7dc (44 B code, 48 B span, TU 25).
 * - Clears g_004b5c58->f.flag14 (+0x14), words[0x0d..0x29] (+0x1a..+0x52), and f.field56 (+0x56).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef union Config44d7b0 {
    struct {
        unsigned char pad00[0x14];
        unsigned char flag14;
        unsigned char pad15[0x41];
        short field56;
    } f;
    short words[0x2c];
} Config44d7b0;

extern Config44d7b0 *g_004b5c58;

void __fastcall t_44d7b0(void)
{
    int i;

    g_004b5c58->f.flag14 = 0;

    for (i = 0xD; i <= 0x29; i++) {
        g_004b5c58->words[i] = 0;
    }

    g_004b5c58->f.field56 = 0;
}
