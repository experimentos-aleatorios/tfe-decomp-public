/*
 * probes/r_42ddd0/READABLE.c -- Clean C reconstruction of 0x0042ddd0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042ddd0..0x0042dec8 (TU 14, GAME, 250 B code / 256 B span).
 * - __fastcall(char *base, char *map5, stack: map1,map2,map3,map4), ret 0x10.
 * - Scans g_004ae6f4 table (8-byte struct entries, 35 entries) for g_00a371d4 match in a or b.
 * - Index = g_004ae6f4[i].idx, mapnum = index / 3.
 * - Level: 6 if g_00a371d6 != 0 && g_00a371d6 != 1 && (*g_004b5c58 & 2) == 0, else 1.
 * - Emits 5 sprintf calls with g_004b33bc ("%sMAP%d\\MAP%d.%03d"), levels base..base+4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Entry4ae6f4 {
    signed char a;
    signed char b;
    unsigned char idx;
    unsigned char pad[5];
} Entry4ae6f4;

extern short g_00a371d4;
extern short g_00a371d6;
extern Entry4ae6f4 g_004ae6f4[];
extern unsigned int *g_004b5c58;
extern const char g_004b33bc[];

extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);

void __fastcall t_42ddd0(char *base, char *map5,
                         char *map1, char *map2, char *map3, char *map4)
{
    short wanted;
    int i;
    int index;
    int mapnum;
    int level;

    wanted = g_00a371d4;
    for (i = 0; i < 35; i++) {
        if (g_004ae6f4[i].a == wanted || g_004ae6f4[i].b == wanted)
            break;
    }

    index = g_004ae6f4[i].idx;
    mapnum = index / 3;

    if (g_00a371d6 != 0 && g_00a371d6 != 1 && (*g_004b5c58 & 2) == 0) {
        level = 6;
    } else {
        level = 1;
    }

    fn_49c8f0(map4, g_004b33bc, base, mapnum, index, level);
    fn_49c8f0(map2, g_004b33bc, base, mapnum, index, level + 1);
    fn_49c8f0(map3, g_004b33bc, base, mapnum, index, level + 2);
    fn_49c8f0(map1, g_004b33bc, base, mapnum, index, level + 3);
    fn_49c8f0(map5, g_004b33bc, base, mapnum, index, level + 4);
}
