/*
 * probes/r_46e9e0/cand.c -- Clean C reconstruction of 0x0046e9e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e9e0..0x0046eb2f (336 B, TU 30, GAME).
 * - Semantics: Three counters are advanced by g_007a0344 and clamped to 63.
 *   Two scale factors are derived from g_007a0340 and g_007a033c; unless both
 *   scales force an early exit, fn_46eb30 computes three outputs which are
 *   scaled/clamped and forwarded to fn_46ecc0.
 * - __fastcall: ECX/EDX carry the first two pointers, one stack argument.
 * - Local declaration order mirrors MSVC 5.0 stack slot allocation.
 */

extern int g_007a033c;
extern int g_007a0340;
extern int g_007a0344;
extern const double g_004aa488;
extern const double g_004aa490;
extern const double g_004aa498;
extern const double g_004aa4a0;

extern void __fastcall fn_46eb30(int a, int b, int c, double *out1, double *out2, double *out3);
extern void __fastcall fn_46ecc0(int *a, int *b, int *c, double out1, double out2, double out3);

void __fastcall t_46e9e0(int *a, int *b, int *c)
{
    double s1;
    double s2;
    double out1;
    double out2;
    double out3;

    *a += g_007a0344;
    if (*a > 63)
        *a = 63;

    *b += g_007a0344;
    if (*b > 63)
        *b = 63;

    *c += g_007a0344;
    if (*c > 63)
        *c = 63;

    s1 = g_004aa490 - (double)g_007a0340 * g_004aa488;
    s2 = g_004aa4a0 - (double)g_007a033c * g_004aa498;

    if (s1 == g_004aa490) {
        if (s2 == g_004aa490)
            return;
    }

    fn_46eb30(*a, *b, *c, &out1, &out2, &out3);

    out3 = out3 * s1;
    if (!(out3 <= g_004aa490))
        out3 = 1.0;

    out2 = out2 * s2;
    if (!(out2 <= g_004aa490))
        out2 = 1.0;

    fn_46ecc0(a, b, c, out1, out2, out3);
}
