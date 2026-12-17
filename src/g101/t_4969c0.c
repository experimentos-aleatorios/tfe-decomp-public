/*
 * probes/r_4969c0/READABLE.c -- Clean C reconstruction of 0x004969c0 (18 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004969c0..0x004969d2 (TU 101, GAME, leaf).
 * - Semantics: rounds (a + b - 1) down to the nearest multiple of b.
 *   Equivalent to align-up-to-multiple then subtract b: ((a+b-1)/b)*b - style
 *   expressed as a += b-1; return a - (a % b);
 * - Calling convention: __fastcall (ecx=a, edx=b).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (32/32 B, differing=0), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

int __fastcall t_4969c0(int a, int b)
{
    a += b - 1;
    return a - (a % b);
}
