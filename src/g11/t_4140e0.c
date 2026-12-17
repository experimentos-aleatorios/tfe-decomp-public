/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004140e0..0x00414150 (TU 11, 99 B code / 112 B span).
 * - Semantics: Advances active slot index g_00a68fc0 upward within [fallback, limit]
 *   until base[12 + v] != 0 (or resets g_00a68fc0 = 0 immediately when base[12] != 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
extern unsigned int *g_004b5c58;
extern unsigned short g_00a68fc0;

void __fastcall t_4140e0(int limit, int fallback)
{
    unsigned short *base;
    int v;

    base = (unsigned short *)g_004b5c58;
    if (base[12] != 0) {
        g_00a68fc0 = 0;
    } else {
        v = (short)g_00a68fc0;
        if (v < fallback) {
            g_00a68fc0 = (unsigned short)fallback;
        }
        v = (short)g_00a68fc0 + 1;
        if (v > limit) {
            g_00a68fc0 = (unsigned short)fallback;
        } else {
            g_00a68fc0 = (unsigned short)v;
        }
        v = (short)g_00a68fc0;

        while (base[12 + v] == 0) {
            v = v + 1;
            if (v > limit) {
                g_00a68fc0 = (unsigned short)fallback;
            } else {
                g_00a68fc0 = (unsigned short)v;
            }
            v = (short)g_00a68fc0;
        }
    }
}
