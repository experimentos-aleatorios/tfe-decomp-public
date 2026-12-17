#include <stdlib.h>
#include <math.h>

extern const double g_004aa490; /* 1.0 */
extern const double g_004aa4a8; /* 1.0 / 63.0 */
extern const double g_004aa4b0; /* 1.0 / 3.0 */
extern const double g_004aa4b8; /* 3.0 */
extern const double g_004aa4c0; /* 0.0 */
extern const double g_004aa4c8; /* -1.0 */
extern const double g_004aa4d0; /* 2 * pi */

/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046eb30..0x0046ecb3 (388 B code / 400 B span), TU 30.
 */
void __fastcall t_46eb30(int a, int b, int c, double *pang, double *pt, double *pavg)
{
    double t;
    double va;
    double vc;
    double vb;
    double mn;
    double sum;

    va = (double)a * g_004aa4a8;
    vb = (double)b * g_004aa4a8;
    vc = (double)c * g_004aa4a8;

    if (va < vb)
        mn = va;
    else
        mn = vb;
    if (mn < vc)
    {
        if (va < vb)
            mn = va;
        else
            mn = vb;
    }
    else
    {
        mn = vc;
    }

    sum = vc + vb + va;
    t = g_004aa490 - (g_004aa4b8 * mn) / sum;
    *pavg = sum * g_004aa4b0;
    *pt = t;

    if (t != 0.0)
    {
        double d1;
        double d2;
        double d3;
        double x;
        double ang;

        d1 = va - vb;
        d2 = va - vc;
        d3 = vb - vc;
        x = (2.0 * va - vb - vc) / (2.0 * sqrt(d1 * d1 + d2 * d3));

        if (x > g_004aa490)
            x = g_004aa490;
        if (x < g_004aa4c8)
            x = -1.0;

        ang = acos(x);
        *pang = ang;
        if (vc > vb)
            *pang = g_004aa4d0 - ang;
        return;
    }
    *pang = 0.0;
}
