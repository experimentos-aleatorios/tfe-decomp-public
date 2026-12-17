/*
 * probes/r_470b60/READABLE.c -- Clean C reconstruction of PC.EXE VA 0x00470b60
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470b60..0x00470b91 (34 B of code, 48 B span incl.
 *   alignment nops), region GAME, TU 30. Direct callers: 0.
 * - Semantics: A one-line forwarding wrapper. The incoming __fastcall
 *   register arguments (ecx, edx) and the incoming stack argument are
 *   forwarded to fn_45c4d0 as its 3rd, 4th and 5th arguments, while its 1st
 *   and 2nd arguments are taken from the globals g_00a8646c and g_007a09bc.
 *   A constant 1 is passed as the 6th argument.
 * - Inputs:  ecx/edx (register args), arg (stack arg, popped via `ret $4`).
 * - Outputs: always the constant 1; the callee's own result is discarded.
 * - Globals: g_00a8646c, g_007a09bc -- both read only.
 * - Calls:   fn_45c4d0 (0x0045c4d0), the sole callee.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 34/34 B of code, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

extern int g_007a09bc;
extern int g_00a8646c;

extern int __fastcall fn_45c4d0(int ecx, int edx, int a3, int a4, int a5, int a6);

int __fastcall t_470b60(int ecx, int edx, int arg)
{
    fn_45c4d0(g_00a8646c, g_007a09bc, ecx, edx, arg, 1);
    return 1;
}
