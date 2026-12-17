/*
 * probes/r_46cbd0/cand.c -- Clean C reconstruction of 0x0046cbd0 (61 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046cbd0..0x0046cc10 (TU 28, GAME).
 * - Semantics: __fastcall(ecx=value, edx=flag). Converts int to double.
 *   flag==0: if (d > 100.0) return d*0.01; else return 100.0.
 *   flag!=0: if (d >= 100.0) return 100.0; else return -d*0.01.
 *   Returns double in ST(0).
 * - Globals: g_004aa430 = 100.0, g_004aa440 = 0.01.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern double g_004aa430;
extern double g_004aa440;

double __fastcall t_46cbd0(int value, int flag)
{
    double d = (double)value;

    if (flag == 0) {
        if (d > g_004aa430) {
            return d * g_004aa440;
        }
    } else {
        if (d >= g_004aa430) {
            return g_004aa430;
        }
        d = -d;
        return d * g_004aa440;
    }
    return g_004aa430;
}
