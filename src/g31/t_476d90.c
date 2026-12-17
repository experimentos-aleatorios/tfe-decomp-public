/*
 * probes/r_476d90/READABLE.c -- Clean C reconstruction of 0x00476d90
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00476d90..0x00476df0 (84 B code / 96 B span, TU 31).
 * - Semantics: Initializes a pool of 2000 entries (stride 0x1c) at g_007a18a0:
 *   sets fields at +0x00,+0x08,+0x10 to 0 and +0x0c to 1. Also clears several
 *   globals (g_007a1888, g_007a188c, g_007a1894, g_007a1890, g_007af360) and
 *   sets g_007a189c=2000, g_007a1898=1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct PoolEntry {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
} PoolEntry; /* sizeof == 0x1c */

extern int g_007a1888;
extern int g_007a188c;
extern int g_007a1890;
extern int g_007a1894;
extern int g_007a1898;
extern int g_007a189c;
extern int g_007af360;
extern PoolEntry g_007a18a0[2000];

void __fastcall t_476d90(void)
{
    int i;
    PoolEntry *p;

    g_007a1888 = 0;
    g_007a188c = 0;
    g_007a1894 = 0;
    g_007a1890 = 0;

    p = &g_007a18a0[0];
    for (i = 2000; i != 0; i--) {
        p->field_00 = 0;
        p->field_08 = 0;
        p->field_0c = 1;
        p->field_10 = 0;
        p++;
    }

    g_007a189c = 2000;
    g_007a1898 = 1;
    g_007af360 = 0;
}
