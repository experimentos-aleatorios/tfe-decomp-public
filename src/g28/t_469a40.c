/*
 * probes/r_469a40/READABLE.c -- Clean C reconstruction of 0x00469a40 (140 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469a40 (TU 28, GAME).
 * - Semantics: If g_0079edb0 is nonzero, copies count entries from
 *   g_0079ad90 into g_0077ac10 as short pairs (v, v+1), computes
 *   g_004b5c68 / 320 into g_007bcec8, initializes globals, calls fn_47b5a0,
 *   restores g_007bcec4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), verify --plant PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

extern int g_0079edb0;
extern int g_007bcec4;
extern int g_0079ad90[];
extern unsigned short g_0077ac10[];
extern unsigned int g_004b5c68;
extern unsigned char g_006b2c10[];
extern unsigned char g_007bce58[];
extern int g_007bce70;
extern int g_007bce74;
extern unsigned int g_007bcec8;

extern void __cdecl fn_47b5a0(void *a, int b, void *c, void *d);

void __fastcall t_469a40(void)
{
    int count;
    int i;
    int saved;
    unsigned int scaled;

    count = g_0079edb0;
    if (count == 0)
        return;

    saved = g_007bcec4;

    for (i = 0; i < count; i++) {
        int v = g_0079ad90[i];
        g_0077ac10[i * 2] = (unsigned short)v;
        g_0077ac10[i * 2 + 1] = (unsigned short)(v + 1);
    }

    scaled = g_004b5c68 / 320u;
    g_007bce70 = 0;
    g_007bce74 = -1;
    g_007bcec8 = scaled;
    g_007bcec4 = 0;
    fn_47b5a0(g_007bce58, count, g_0077ac10, g_006b2c10);
    g_007bcec4 = saved;
}
