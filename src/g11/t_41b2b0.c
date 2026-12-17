/*
 * t_41b2b0.c -- Clean C reconstruction of 0x0041b2b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b2b0..0x0041b2c0 (TU 11, 5 B code / 16 B span).
 * - Semantics: Always returns 1 (true), cleaning 1 stack argument (__fastcall).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

unsigned char __fastcall t_41b2b0(int a, int b, int c)
{
    (void)a;
    (void)b;
    (void)c;
    return 1;
}
