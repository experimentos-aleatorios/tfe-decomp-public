#include <stdio.h>
/*
 * probes/r_468e80/cand.c -- Clean C reconstruction of 0x00468e80 (179 B code / 192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00468e80..0x00468f33 (TU 28, GAME).
 * - __fastcall inputs: int *value (ecx), int max (edx), then six stack args:
 *   min, step, key, label, drawB, drawA.
 * - g_005ea754 points to a table of plain fastcall function pointers:
 *   +0x118 drawText(char *buf, int b, int a), +0x154 isKeyDown(int key).
 * - While `key` and VK_ADD/VK_SUBTRACT are held, nudges *value by step when it
 *   is outside [min,max]; formats "%s: %d" and dispatches the draw call.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct InputTable {
    char pad0[0x118];
    void (__fastcall *drawText)(char *buf, int b, int a);
    char pad11c[0x154 - 0x11c];
    int (__fastcall *isKeyDown)(int key);
} InputTable;

extern InputTable *g_005ea754;
extern const char g_004b7d34[];
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);

void __fastcall t_468e80(int *value, int max, int min, int step,
                         int key, const char *label, int drawB, int drawA)
{
    char buf[40];

    if (g_005ea754->isKeyDown(key) && g_005ea754->isKeyDown(107)) {
        if (*value < min)
            *value += step;
    }

    if (g_005ea754->isKeyDown(key) && g_005ea754->isKeyDown(109)) {
        if (*value > max)
            *value -= step;
    }

    fn_49c8f0(buf, g_004b7d34, label, *value);
    g_005ea754->drawText(buf, drawB, drawA);
}
