#include <math.h>
extern double __fastcall fn_46cc10(int a, int b);
extern double g_004b86c0; /* 0.5 */

double __fastcall t_46cc50(int a, int b)
{
    double d, r;
    d = fn_46cc10(a, b);
    r = pow(d, g_004b86c0);
    return r;
}
