/*
 * probes/r_41b930/cand.c -- Clean C reconstruction of 0x0041b930 (27 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b930..0x0041b950 (TU 11, GAME).
 * - Semantics: Calls fn_41b210(); if it returns 0x10, calls fn_41b220(0) and
 *   returns that byte; otherwise returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern char __fastcall fn_41b210(int value);
extern char __fastcall fn_41b220(int value);

char __fastcall t_41b930(void)
{
    char result;

    result = 0;
    if (fn_41b210(0) == 0x10) {
        result = fn_41b220(0);
    }
    return result;
}
