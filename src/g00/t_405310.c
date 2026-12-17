/*
 * src/g00/t_405310.c -- Clean C reconstruction of 0x00405310 (118 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00405310..0x00405390 (TU 0, GAME).
 * - Semantics: Marks bit `index` in g_004b5c58[0x16], sets g_004c634c = 1, clears bit 10
 *   and sets bits 0..1 on the 28-byte entry in g_004ae430 referenced by g_004ad144[index].slot,
 *   then clears the leading flag byte of all 8 entries in g_004ad144[0..7].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry48 {
    unsigned char flag;
    unsigned char slot;
    unsigned char pad[0x46];
} Entry48; /* sizeof == 0x48 */

typedef struct Slot28 {
    unsigned int f00;
    unsigned int flags;
    unsigned int pad[5];
} Slot28; /* sizeof == 0x1c */

extern unsigned char *g_004b5c58;
extern unsigned char g_004c634c;
extern Slot28 *g_004ae430;
extern Entry48 g_004ad144[8];

void __fastcall t_405310(int index)
{
    unsigned char *p;
    unsigned char mask;
    unsigned int *q;
    int i;

    p = g_004b5c58;
    mask = 1;
    mask <<= (unsigned char)index;
    g_004c634c = 1;
    p[0x16] |= mask;

    q = &g_004ae430[g_004ad144[index].slot].flags;
    *q &= ~0x00000400u;

    q = &g_004ae430[g_004ad144[index].slot].flags;
    *q |= 0x00000003u;

    for (i = 0; i < 8; i++) {
        g_004ad144[i].flag = 0;
    }
}
