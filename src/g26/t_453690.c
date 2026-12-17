/*
 * probes/r_453690/cand.c -- Clean C reconstruction of 0x00453690 (72 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00453690..0x004536d8 (TU 26, GAME).
 * - Semantics: If two 16-bit ids differ, append a 10-byte record
 *   (word a, word b, byte flag at +9) to the global table at
 *   g_00a69b40 indexed by g_00a6936c, then increment the count.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a6936c;
extern unsigned char g_00a69b40[];

void __fastcall t_453690(unsigned short a, unsigned short b, unsigned char flag)
{
    int idx;
    unsigned char *base;

    if (a == b)
        return;

    base = g_00a69b40;
    idx = g_00a6936c;
    base[idx * 10 + 9] = flag;
    idx = g_00a6936c;
    *(unsigned short *)(base + idx * 10 + 0) = a;
    idx = g_00a6936c;
    *(unsigned short *)(base + idx * 10 + 2) = b;
    idx = g_00a6936c;
    g_00a6936c = idx + 1;
}
