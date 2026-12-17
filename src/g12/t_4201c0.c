/*
 * probes/r_4201c0/READABLE.c -- Clean C reconstruction of 0x004201c0 (23 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004201c0..0x004201e0 (TU 12, GAME).
 * - Semantics: If input x is zero, returns 0. Otherwise calls fn_418d80(x) and returns
 *   its result modulo x (signed idiv remainder).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 23/23 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern int __fastcall fn_418d80(int x);

int __fastcall t_4201c0(int x)
{
    if (x != 0) {
        int q = fn_418d80(x);
        return q % x;
    }
    return 0;
}
