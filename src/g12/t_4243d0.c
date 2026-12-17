/*
 * probes/r_4243d0/READABLE.c -- Clean C reconstruction of 0x004243d0 (3 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004243d0..0x004243e0 (TU 12).
 * - Semantics: No-op leaf; __fastcall callee cleans 8 bytes of stack (4 params total).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 3/3 code bytes, 0 differing; lawcheck --strict-code CLEAN; verify --plant PLANT OK.
 */

void __fastcall t_4243d0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
}
