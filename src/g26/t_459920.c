/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459920..0x00459977 (87 B code, 96 B span)
 * - Semantics: fills two int tables of 8192 entries with scaled cos/sin.
 *   For i in [0,8192): idx = i*2 - 8192; a = idx * 0.000095873802f;
 *   g_00535858[i] = (int)(cos(a) * 10000.0);
 *   g_0053d858[i] = (int)(sin(a) * 10000.0);
 * - Globals: g_00535858[8192] (cos), g_0053d858[8192] (sin)
 * - Constants: g_004aa2d4 = 0.000095873802f (float), g_004aa2c0 = 10000.0 (double)
 */

#include <math.h>

extern int g_00535858[8192];
extern int g_0053d858[8192];
extern float g_004aa2d4;
extern double g_004aa2c0;

void __fastcall t_459920(void)
{
    int i;
    int idx;

    idx = -8192;
    for (i = 0; i < 0x2000; i++) {
        double a;
        a = idx * g_004aa2d4;
        g_00535858[i] = (int)(cos(a) * g_004aa2c0);
        g_0053d858[i] = (int)(sin(a) * g_004aa2c0);
        idx += 2;
    }
}
