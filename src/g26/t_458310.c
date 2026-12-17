/*
 * probes/r_458310/READABLE.c -- Clean C reconstruction of 0x00458310 (5 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458310..0x00458314 (GAME / TU 26), 19 direct callers,
 *   no callees, no IAT imports, no strings.
 * - Semantics: trivial leaf stub that reports a zero/false result. Under
 *   __fastcall the first two 32-bit arguments arrive in ECX/EDX and the
 *   remaining two occupy 8 bytes of stack, so the callee cleans them with
 *   `ret 8`; the body just zeroes EAX and returns.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 5 B code / 16 B span, 0 differing bytes, lawcheck
 *   --strict-code CLEAN, verify.py --plant PLANT OK.
 */

int __fastcall t_458310(int arg0, int arg1, int arg2, int arg3)
{
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}
