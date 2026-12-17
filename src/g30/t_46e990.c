/*
 * probes/r_46e990/READABLE.c -- Clean C reconstruction of 0x0046e990 (t_46e990)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e990..0x0046e9d2 (66 B code / 80 B span), TU 30 (GAME).
 * - Semantics: Performs 6 sequential calls to fn_45ee00 with the globals
 *   g_00a84160, g_00a84490, g_00a8414c, g_00a8416c, g_00a844ec, g_00a84154.
 *   The final call is emitted as a tail jump by the compiler.
 * - Inputs: none. Outputs: side effects in fn_45ee00.
 * - Globals: 6 extern pointers/objects passed by value in ECX (__fastcall).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_45ee00(void *p);

extern void *g_00a84160;
extern void *g_00a84490;
extern void *g_00a8414c;
extern void *g_00a8416c;
extern void *g_00a844ec;
extern void *g_00a84154;

void __fastcall t_46e990(void)
{
    fn_45ee00(g_00a84160);
    fn_45ee00(g_00a84490);
    fn_45ee00(g_00a8414c);
    fn_45ee00(g_00a8416c);
    fn_45ee00(g_00a844ec);
    fn_45ee00(g_00a84154);
}
