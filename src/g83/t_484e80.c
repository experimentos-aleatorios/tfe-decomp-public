/*
 * probes/r_484e80/READABLE.c -- Clean C reconstruction of 0x00484e80 (28 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484e80..0x00484ea0 (TU 83, GAME).
 * - Semantics: Fastcall wrapper taking (a in ECX, b in EDX, c on stack).
 *   Calls fn_484e50(b) and forwards its return value as the middle argument
 *   to fn_484e10(a, r, c), returning fn_484e10's result.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int __fastcall fn_484e50(int b);
extern int __fastcall fn_484e10(void *a, int b, int c);

int __fastcall t_484e80(void *a, int b, int c)
{
    int r;
    r = fn_484e50(b);
    return fn_484e10(a, r, c);
}
