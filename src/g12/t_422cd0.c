/*
 * probes/r_422cd0/cand.c -- Clean C reconstruction of 0x00422cd0 (55 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422cd0..0x00422d10 (TU 12).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Semantics: Calls a sequence of init/subsystem functions, passing through
 *   the incoming ecx argument to the first fn_458320 call, then tail-calls
 *   fn_458480 with &g_0044f620.
 */

extern char g_0044f620[];

extern int __fastcall fn_458320(int arg);
extern void __fastcall fn_41af90(void);
extern void __fastcall fn_458300(void);
extern void __fastcall fn_448cb0(void);
extern void __fastcall fn_457de0(void);
extern int __fastcall fn_458480(int arg);

void __fastcall t_422cd0(int arg)
{
    fn_458320(arg);
    fn_458320(3);
    fn_41af90();
    fn_458300();
    fn_448cb0();
    fn_458320(1);
    fn_457de0();
    fn_458480((int)g_0044f620);
}
