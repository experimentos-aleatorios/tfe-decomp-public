/*
 * probes/r_438790/READABLE.c -- Clean C reconstruction of 0x00438790 (80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00438790..0x004387e0 (TU 19, GAME).
 * - Semantics: Clears bits 0x51E0 in the flags word pointed to by
 *   g_004b5c58 and ORs in g_00a3668c. Resets g_00a36684, g_00a36690,
 *   and g_00a371c0 to 0, sets g_00a36688 to 300, then initializes
 *   256 16-byte entries at g_00a2e0c0 with v = -1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned int *g_004b5c58;
extern unsigned int g_00a3668c;
extern unsigned int g_00a36684;
extern unsigned int g_00a36688;
extern unsigned int g_00a36690;
extern unsigned int g_00a371c0;

typedef struct Entry16 {
    short v;
    short pad[7];
} Entry16; /* sizeof == 0x10 */

extern Entry16 g_00a2e0c0[256];

void __fastcall t_438790(void)
{
    unsigned int *p;
    int i;

    p = g_004b5c58;
    *p &= 0xFFFFAE1Fu;
    p = g_004b5c58;
    *p |= g_00a3668c;

    g_00a36684 = 0;
    g_00a36690 = 0;
    g_00a371c0 = 0;
    g_00a36688 = 300;

    for (i = 0; i < 256; i++) {
        g_00a2e0c0[i].v = -1;
    }
}
