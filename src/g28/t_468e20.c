/*
 * probes/r_468e20/READABLE.c -- Clean C reconstruction of 0x00468e20 (8 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00468e20..0x00468e2f (region/TU: GAME / TU 28), 8 bytes of
 *   code followed by 8 bytes of inter-function padding (0x90).
 * - Semantics: constant-true stub. All four arguments are ignored and the result is
 *   always 1 (EAX = 1). No globals, no IAT imports, no strings, leaf function.
 * - Calling convention: __fastcall with four int arguments -- the first two arrive in
 *   ECX/EDX, the remaining two on the stack, so the callee pops 8 bytes ("ret 8").
 *   This matches the /Gr (fastcall-by-default) build flags of the original toolchain.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

int __fastcall t_468e20(int arg0, int arg1, int arg2, int arg3)
{
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 1;
}
