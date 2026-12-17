/*
 * probes/r_46fdb0/cand.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046fdb0 (TU 30, GAME); 177 B code / 192 B span.
 * - Semantics: fills 64-byte table g_007a06a0 with a gradient based on
 *   g_004b8bc0 (hi) / g_004b8bbc (lo), then notifies engine.
 * - Loop uses a running counter v = hi+1-i stored in stack slot, matching
 *   target fild/fidiv/fchs/fmul order.
 */
#include <math.h>

extern int g_004b8bc0;
extern int g_004b8bbc;
extern void *g_004b8bb4;
extern const float g_004b8bb8;
extern const double g_004aa510;
extern unsigned char g_007a06a0[];

extern void __stdcall fn_47e1d0(int a);
extern void __stdcall fn_47e1f0(void *p);
extern void __stdcall fn_47e430(int a);

#pragma intrinsic(exp)

void __fastcall t_46fdb0(void)
{
    int hi;
    int lo;
    int i;
    int v;

    fn_47e1d0(2);
    hi = g_004b8bc0;
    lo = g_004b8bbc;
    v = hi + 1;
    i = 0;
    do {
        if (i < lo) {
            g_007a06a0[i] = 0;
        } else if (i > hi) {
            g_007a06a0[i] = 0xff;
        } else {
            int den;
            float x;
            den = hi - lo + 1;
            x = -((float)v / den);
            g_007a06a0[i] = (unsigned char)(exp(x * g_004b8bb8) * g_004aa510);
        }
        i++;
        v--;
    } while (i < 0x40);
    fn_47e1f0(g_007a06a0);
    fn_47e430((int)g_004b8bb4 & 0xffffff);
}
