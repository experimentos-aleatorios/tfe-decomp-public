/*
 * probes/r_406990/cand.c -- Clean C reconstruction of 0x00406990
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406990..0x0040699b (11 B code, 16 B span incl. NOP padding)
 * - TU 0 / GAME. 2 direct callers.
 * - Semantics: Stores the __fastcall ecx argument into g_004c63ac, then tail-calls
 *   fn_406710 with the same __fastcall argument.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_004c63ac;
extern void __fastcall fn_406710(int arg);

void __fastcall t_406990(int arg)
{
    g_004c63ac = arg;
    fn_406710(arg);
}
