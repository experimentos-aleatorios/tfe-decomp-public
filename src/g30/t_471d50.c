/*
 * src/g30/t_471d50.c -- Clean C reconstruction of 0x00471d50 (47 B code / 48 B span + 24 B .rdata)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471d50..0x00471d80 (TU 30, GAME) + .rdata 0x004aa528..0x004aa540 (0.0, 2.0, 1.0).
 * - Semantics: Normalizes integer ratio into [-1.0, 1.0]: returns 0.0 if (c - b) == 0,
 *   else ((double)a / (double)(c - b)) * 2.0 - 1.0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B .text + 24/24 B .rdata, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

double __fastcall t_471d50(int a, int b, int c)
{
    int denom = c - b;
    if (denom == 0)
        return 0.0;
    return (double)a / (double)denom * 2.0 - 1.0;
}
