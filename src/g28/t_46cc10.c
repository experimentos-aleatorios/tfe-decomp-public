/* Clean C reconstruction of 0x0046cc10..0x0046cc50 (2-fn span, 64 B, TU 28)
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */
extern double g_004aa448; /* 1.0 */
extern double g_004aa450; /* 0.0 */
extern double __fastcall fn_46cae0(int sel, int row);
extern void __fastcall fn_46caa0(void);

double __fastcall t_46cc10(int sel, int row)
{
    double v;

    v = fn_46cae0(sel, row);
    if (v > g_004aa448) {
        v = g_004aa448;
    }
    if (v < g_004aa450) {
        v = g_004aa450;
    }
    return v;
}

void __fastcall t_46cc40(void)
{
    fn_46caa0();
}
