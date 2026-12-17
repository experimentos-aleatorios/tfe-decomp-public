/*
 * src/g11/t_414150.c -- Clean C reconstruction of 0x00414150 (99 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414150..0x004141c0 (TU 11, GAME).
 * - Semantics: Decrements and wraps active slot index g_00a68fc0 within [min_idx, max_idx]
 *   until base[12 + v] != 0 (or resets g_00a68fc0 = 0 immediately when base[12] != 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int *g_004b5c58;
extern unsigned short g_00a68fc0;

void __fastcall t_414150(int min_idx, int max_idx)
{
    unsigned short *base;
    int v;

    base = (unsigned short *)g_004b5c58;
    if (base[12] != 0) {
        g_00a68fc0 = 0;
        return;
    }

    v = (short)g_00a68fc0;
    if (v > max_idx) {
        g_00a68fc0 = (unsigned short)max_idx;
    }
    v = (short)g_00a68fc0 - 1;
    if (v < min_idx) {
        g_00a68fc0 = (unsigned short)max_idx;
    } else {
        g_00a68fc0 = (unsigned short)v;
    }
    v = (short)g_00a68fc0;

    while (base[12 + v] == 0) {
        v = v - 1;
        if (v < min_idx) {
            g_00a68fc0 = (unsigned short)max_idx;
        } else {
            g_00a68fc0 = (unsigned short)v;
        }
        v = (short)g_00a68fc0;
    }
}
