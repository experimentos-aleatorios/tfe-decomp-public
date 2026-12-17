/*
 * probes/r_442330/READABLE.c
 *
 * MATCHED: 0x00442330..0x00442380 (67 B code / 80 B span, TU g23)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 4/4 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Sections: `.text` only (no `.rdata`/`.data`/`.bss`).
 * - Semantics: For 5 entries, tests bit `i` of g_00a5c340; copies g_00a5c3c0[i].val
 *   (stride 0x80) or -1 into g_004b5828->items[i].val (offset +0x48, stride 0x1c).
 * - Breakthrough: Modeling `g_004b5828` as a real `Owner *` struct with a stride-0x1c
 *   `items[5]` array + stride-0x80 `Slot80 g_00a5c3c0[5]` (eliminating raw pointer math)
 *   together with `<stdio.h>` + `<stdlib.h>` flipped the 1-byte SIB at `+0x34`
 *   (`[esi+ecx*1+0x48]` -> `[ecx+esi*1+0x48]`, `d=1 -> 0`).
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Owner442330 {
    unsigned char pad0[0x48];
    struct {
        short val;
        unsigned char pad[0x1a];
    } items[5];
} Owner442330;

typedef struct Slot80 {
    unsigned char val;
    unsigned char pad[0x7f];
} Slot80;

extern unsigned char g_00a5c340;
extern Slot80 g_00a5c3c0[5];
extern Owner442330 *g_004b5828;

void __fastcall t_442330(void)
{
    int i;
    for (i = 0; i < 5; i++) {
        int v;
        if (g_00a5c340 & (1 << i))
            v = g_00a5c3c0[i].val;
        else
            v = -1;
        g_004b5828->items[i].val = (short)v;
    }
}
