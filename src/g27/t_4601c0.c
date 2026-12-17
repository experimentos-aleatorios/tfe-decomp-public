/*
 * probes/r_4601c0/READABLE.c -- Clean C reconstruction of 0x004601c0 (84 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004601c0..0x00460220 (TU 27, GAME).
 * - Semantics: Initializes a 2000-entry table at g_005db410 (stride 0x1c):
 *   clears four globals (g_005db3f8/fc/400/404), then for each entry sets
 *   field_00=0, field_08=0, field_0c=1, field_10=0. Finally sets
 *   g_005db40c=2000, g_005db408=1, g_005e8ed0=0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry4601c0 {
    int field_00;
    int pad_04;
    int field_08;
    int field_0c;
    int field_10;
    int pad_14;
    int pad_18;
} Entry4601c0; /* sizeof == 0x1c */

extern int g_005db3f8;
extern int g_005db3fc;
extern int g_005db400;
extern int g_005db404;
extern int g_005db408;
extern int g_005db40c;
extern Entry4601c0 g_005db410[2000];
extern int g_005e8ed0;

void __fastcall t_4601c0(void)
{
    int i;
    Entry4601c0 *p;

    g_005db3f8 = 0;
    g_005db3fc = 0;
    g_005db404 = 0;
    g_005db400 = 0;

    p = g_005db410;
    for (i = 2000; i != 0; i--) {
        p->field_00 = 0;
        p->field_08 = 0;
        p->field_0c = 1;
        p->field_10 = 0;
        p++;
    }

    g_005db40c = 2000;
    g_005db408 = 1;
    g_005e8ed0 = 0;
}
