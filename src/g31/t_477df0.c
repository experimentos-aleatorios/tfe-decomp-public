/*
 * probes/r_477df0/READABLE.c -- Clean C reconstruction of 0x00477df0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477df0..0x00477e44 (84 B code / 96 B span)
 * - Semantics: Initializes globals and a 2000-entry pool at g_007af380.
 *   Clears g_007af368/6c/374/370, then for each of 0x7d0 entries (stride 0x1c)
 *   sets f_00=0, f_08=0, f_0c=1, f_10=0. Finally sets g_007af37c=0x7d0,
 *   g_007af378=1, g_007bce40=0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, screen PASS, verify PLANT OK.
 */

extern int g_007af368;
extern int g_007af36c;
extern int g_007af370;
extern int g_007af374;
extern int g_007af378;
extern int g_007af37c;
extern int g_007bce40;

typedef struct Entry {
    int f_00;
    int f_04;
    int f_08;
    int f_0c;
    int f_10;
    int f_14;
    int f_18;
} Entry; /* sizeof == 0x1c */

extern Entry g_007af380[];

void __fastcall t_477df0(void)
{
    Entry *p;
    int i;

    g_007af368 = 0;
    g_007af36c = 0;
    g_007af374 = 0;
    g_007af370 = 0;

    p = g_007af380;
    for (i = 0x7d0; i > 0; i--) {
        p->f_00 = 0;
        p->f_08 = 0;
        p->f_0c = 1;
        p->f_10 = 0;
        p++;
    }

    g_007af37c = 0x7d0;
    g_007af378 = 1;
    g_007bce40 = 0;
}
