/*
 * src/g11/t_41b1b0.c -- Clean C reconstruction of 0x0041b1b0 (96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b1b0..0x0041b210 (TU 11, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a5c640;
extern int g_00a5c644;
extern int g_00a5c648;
extern int g_00a5c64c;
extern int g_00a5c650;
extern int g_00a5c654;
extern int g_00a5c658;
extern int g_00a5c65c;

extern void __fastcall fn_458320(int);

void __fastcall t_41b1b0(void)
{
    fn_458320(g_00a5c640);
    fn_458320(g_00a5c644);
    fn_458320(g_00a5c648);
    fn_458320(g_00a5c64c);
    fn_458320(g_00a5c650);
    fn_458320(g_00a5c654);
    fn_458320(g_00a5c658);
    fn_458320(g_00a5c65c);
}
