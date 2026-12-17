/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00444d40 (99 B code / 112 B span), TU 24 (GAME).
 * - Walks 32 active slots (stride 31 ints / 62 shorts) and adjusts flagged
 *   timestamps at p[-1], p[0], p[1] by (g_004c6538 - arg).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 /nologo /Gr /O2 /c under wibo 1.2.0.
 */
extern int g_004c6538;
extern short g_00a2fc56;
extern int g_00a2fc0c;

typedef struct L { short *fp; int *p; int *end; int base; } L;

void __fastcall t_444d40(int arg)
{
    L loc;
    loc.fp = &g_00a2fc56;
    loc.p = &g_00a2fc0c;
    loc.end = &g_00a2fc0c + 32 * 31;
    loc.base = g_004c6538;

    while ((int)loc.p < (int)loc.end) {
        int flags = *loc.fp;
        if (flags != 0 && (flags & 0x0200)) {
            if (flags & 0x0040) {
                int v = loc.p[-1];
                v += loc.base - arg;
                loc.p[-1] = v;
            }
            if (flags & 0x0080) {
                int v = loc.p[0];
                v += loc.base - arg;
                loc.p[0] = v;
            }
            if (flags & 0x0100) {
                int v = loc.p[1];
                v += loc.base - arg;
                loc.p[1] = v;
            }
        }
        loc.p += 31;
        loc.fp += 62;
    }
}
