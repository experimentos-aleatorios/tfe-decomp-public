#include <math.h>
extern const double g_004aa490;
extern const double g_004aa4b0;
extern const double g_004aa4c8;
extern const double g_004aa4d8;
extern const double g_004aa4e0;
extern const double g_004aa4e8;
extern const double g_004aa4f0;
extern const double g_004aa4f8;

void __fastcall t_46ecc0(int *out0, int *out1, int *out2, double h, double s, double scale)
{
    double p, r, q;
    double d0, d1, d2;
    if (h <= g_004aa4d8) {
        q = g_004aa4b0 * (g_004aa490 - s);
        p = g_004aa4b0 * (s * cos(h) / cos(g_004aa4e0 - h) - g_004aa4c8);
        r = g_004aa490 - (q + p);
    } else if (h <= g_004aa4e8) {
        double t = h - g_004aa4d8;
        p = g_004aa4b0 * (g_004aa490 - s);
        r = g_004aa4b0 * (s * cos(t) / cos(g_004aa4e0 - t) - g_004aa4c8);
        q = g_004aa490 - (p + r);
    } else {
        double t = h - g_004aa4e8;
        r = g_004aa4b0 * (g_004aa490 - s);
        q = g_004aa4b0 * (s * cos(t) / cos(g_004aa4e0 - t) - g_004aa4c8);
        p = g_004aa490 - (r + q);
    }
    *out0 = (int)(p * scale * g_004aa4f0);
    *out1 = (int)(r * scale * g_004aa4f0);
    *out2 = (int)(q * scale * g_004aa4f0);

    if (*out0 < 0) *out0 = 0;
    if (*out1 < 0) *out1 = 0;
    if (*out2 < 0) *out2 = 0;

    d0 = (double)*out0;
    if (d0 > g_004aa4f8) {
        double k = g_004aa4f8 / d0;
        *out0 = (int)(d0 * k);
        *out1 = (int)(k * (double)*out1);
        *out2 = (int)(k * (double)*out2);
    }
    if ((double)*out1 > g_004aa4f8) {
        double k = g_004aa4f8 / (double)*out1;
        *out0 = (int)(k * (double)*out0);
        *out1 = (int)(k * (double)*out1);
        *out2 = (int)(k * (double)*out2);
    }
    if ((double)*out2 > g_004aa4f8) {
        double k = g_004aa4f8 / (double)*out2;
        *out0 = (int)(k * (double)*out0);
        *out1 = (int)(k * (double)*out1);
        *out2 = (int)(k * (double)*out2);
    }
}
