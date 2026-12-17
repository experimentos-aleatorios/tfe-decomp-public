/*
 * src/g00/t_40c1d0.c -- Clean C reconstruction of 0x0040c1d0 (41 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040c1d0..0x0040c200 (TU 0, GAME, leaf).
 * - Semantics: Copies a 3x3 matrix of signed 16-bit shorts (PS1 rotation matrix) from src to dst.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

void __fastcall t_40c1d0(short src[3][3], short dst[3][3])
{
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            dst[i][j] = src[i][j];
}
