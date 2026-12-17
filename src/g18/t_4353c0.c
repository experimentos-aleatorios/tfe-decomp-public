/*
 * probes/r_4353c0/cand.c -- Clean C reconstruction of 0x004353c0 (143 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004353c0..0x0043544f (TU 18, GAME).
 * - Semantics: Resets HUD/menu state globals. If g_00a37238 is set, calls
 *   fn_435240(). Clears a cluster of word/dword globals at 0x00a37220..0x00a37238,
 *   sets 0x00a3722e = 0xFFFE and 0x00a37224 = 1. Then clears 18 entries in the
 *   word table at 0x004b36fa (stride 20 bytes), indexed by (i + base*18)*10
 *   as shorts, where base is 1 when g_004c6560->byte2f2 >= 2, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct State4353c0 {
    unsigned char pad0[0x2f2];
    unsigned char byte2f2;
} State4353c0;

extern int   g_00a37220;
extern short g_00a37224;
extern short g_00a37226;
extern short g_00a37228;
extern short g_00a3722a;
extern short g_00a3722e;
extern short g_00a37230;
extern short g_00a37232;
extern short g_00a37234;
extern short g_00a37236;
extern short g_00a37238;

extern State4353c0 *g_004c6560;
extern short g_004b36fa[];

extern void __fastcall fn_435240(void);

void __fastcall t_4353c0(void)
{
    State4353c0 *p;
    int i;

    if (g_00a37238 != 0) {
        fn_435240();
    }

    p = g_004c6560;
    g_00a37232 = 0;
    g_00a3722a = 0;
    g_00a37234 = 0;
    g_00a37236 = 0;
    g_00a3722e = (short)0xFFFE;
    g_00a37230 = 0;
    g_00a37238 = 0;
    g_00a37220 = 0;
    g_00a37228 = 0;
    g_00a37226 = 0;
    g_00a37224 = 1;

    for (i = 0; i < 18; i++) {
        int base;
        base = (p->byte2f2 >= 2) ? 1 : 0;
        g_004b36fa[(i + base * 18) * 10] = 0;
    }
}
