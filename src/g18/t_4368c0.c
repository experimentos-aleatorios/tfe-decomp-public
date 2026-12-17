#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * probes/r_4368c0/cand.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004368c0 (TU 18, GAME).
 * - Chained assignment g_004c6408 = (g_004c64c0 |= mask) emits the exact separate
 *   store pair used in each taken branch of the target.
 * - The guard jumps to the shared tail; all other branches return directly.
 */

extern unsigned int *g_004b5c58;
extern int g_004c64c0;
extern int g_004c6408;

int __fastcall fn_4582e0(void *this);

void __fastcall t_4368c0(void)
{
    if (*g_004b5c58 & 0x200000u) return;
    g_004c64c0 &= 0xffff4057u;
    if (fn_4582e0((void *)0x74)) { g_004c64c0 |= 0x0f00; }
    else if (fn_4582e0((void *)0x76)) { g_004c64c0 |= 0x0200; }
    else if (fn_4582e0((void *)0x0d)) { g_004c64c0 |= 0x0008; }
    else if (fn_4582e0((void *)0x1b)) { g_004c64c0 |= 0x1000; }
    else if (fn_4582e0((void *)0x25)) { g_004c64c0 |= 0x0080; }
    else if (fn_4582e0((void *)0x27)) { g_004c64c0 |= 0x0020; }
    else if (fn_4582e0((void *)0x6d)) { g_004c64c0 |= 0x8000; }
    else if (fn_4582e0((void *)0x6b)) { g_004c64c0 |= 0x2000; }
    g_004c6408 = g_004c64c0;
}
