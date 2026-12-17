/*
 * src/g11/t_415170.c -- Clean C reconstruction of 0x00415170 (TU 11, GAME).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00415170..0x00415290 (279 B code / 288 B span, 14 relocs).
 * - Semantics: activates timed event/cutscene trigger from entity flags (f28 & 0x1000),
 *   records global timer/handle in g_00a366bc/g_00a366c0, sets state flags in g_00a5c7b4
 *   and index in g_00a5c7b6, and schedules start/end timestamps g_00a5c7b8 / g_00a5c7bc
 *   from g_00a36034[idx] scaled by 24000 / 10 / 60 relative to g_004c6538.
 * - Redeemed off docs/HELD_BACK.md: authentic `void __fastcall` signature with clean
 *   early `return;` exits and `v1 += g_004c6538; r += g_004c6538;`.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>

typedef struct Ent0 {
    unsigned char pad0[0x0e];
    unsigned char f0e;
} Ent0;

typedef struct Ent {
    Ent0 *p0;
    unsigned char pad4[0x20];
    unsigned int f24;
    unsigned int f28;
    unsigned char pad2c[6];
    unsigned short f32;
} Ent;

typedef struct Tbl20 {
    short a;
    short b;
    unsigned char pad4[16];
} Tbl20;

extern unsigned int g_00a2da50;
extern unsigned int *g_00a2fa00;
extern unsigned int g_00a366bc;
extern unsigned int g_00a366c0;
extern short g_00a5c7b4;
extern unsigned short g_00a5c7b6;
extern int g_00a5c7b8;
extern int g_00a5c7bc;
extern Tbl20 g_00a36034[];
extern int g_004c6538;
extern unsigned int __fastcall fn_440a10(unsigned int arg);

void __fastcall t_415170(Ent *ent)
{
    int v;
    signed char b;
    int v1;
    int v2;
    int r;

    v = ent->f28;
    if ((v & 0x1000) == 0)
        return;
    g_00a366bc = g_00a2da50;
    g_00a366c0 = fn_440a10(g_00a2fa00[(unsigned int)ent->f32 * 9]);
    b = (signed char)((Ent0 *)ent->p0)->f0e;
    if (b == 0)
        return;
    if ((g_00a5c7b4 & 0x10) != 0)
        return;
    g_00a5c7b4 |= 0x10;
    v = (unsigned int)b & 0xffu;
    v--;
    g_00a5c7b6 = (unsigned short)v;
    if (ent->f24 & 0x20000000)
        g_00a5c7b4 |= 0x8000;
    v1 = ((int)g_00a36034[v].a * 24000) / 10 / 60;
    v2 = ((int)g_00a36034[v].b * 24000) / 10 / 60;
    r = v1 - v2;
    v1 += g_004c6538;
    r += g_004c6538;
    g_00a5c7b8 = v1;
    g_00a5c7bc = r;
}
