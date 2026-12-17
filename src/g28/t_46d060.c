#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * probes/r_46d060/cand.c -- Clean C reconstruction of 0x0046d060
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d060..0x0046d170 (263 B code / 272 B span)
 * - Semantics: Scans 16 joysticks x 5 axes then 143 buttons. On first active
 *   axis above 0.9 threshold, formats "Joy%d"/"Jpd%d" into buf and appends axis
 *   name from g_004b86a8. On first active button, formats "Joy%db%d".
 *   g_00a84500[base+j] tracks whether axis was in [0.25,0.9] range.
 * - BREAKTHROUGH: ebp holds constant 1 for g_00a84500 store; use `one` var.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#pragma intrinsic(strcpy)

extern unsigned int g_00a84500[0x50];
extern const double g_004aa468; /* 0.25 */
extern const double g_004aa470; /* 0.9 */
extern char *g_004b86a8[];

extern const char g_004b88c4[]; /* "Joy%db%d" */
extern const char g_004b88d0[]; /* "Jpd%d" */
extern const char g_004b88d8[]; /* "Joy%d" */

extern double __fastcall fn_46cc50(int axis, int joy);
extern int __fastcall fn_46cc70(int j, int i);
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);

void __fastcall t_46d060(char *buf)
{
    int i;
    int one;
    int j;

    i = 0;
    one = 1;
    while (i < 16) {
        j = 0;
loop_axis_start:
        {
            double val;
            val = fn_46cc50(j, i);
            if (val < g_004aa468) {
                /* fall through to fcomp 0.9 at 0xa5 */
            } else if (val <= g_004aa470) {
                g_00a84500[i * 5 + j] = one;
                goto next_axis;
            }
            if (val > g_004aa470) {
                if (g_00a84500[i * 5 + j] != 0) {
                    fn_49c8f0(buf, g_004b88d8, i + 1);
                } else {
                    fn_49c8f0(buf, g_004b88d0, i + 1);
                }
                strcat(buf, g_004b86a8[j]);
                return;
            }
        }
next_axis:
        j++;
        if (j < 5)
            goto loop_axis_start;

        j = 0;
loop_btn:
        if (fn_46cc70(j, i) != 0) {
            fn_49c8f0(buf, g_004b88c4, i + 1, j + 1);
            return;
        }
        j++;
        if (j < 0x8f)
            goto loop_btn;

        i++;
    }
}
