/*
 * probes/r_458780/READABLE.c -- Clean C reconstruction of 0x00458780 (137 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458780..0x00458810 (TU 26, GAME, 137 B code / 144 B span).
 * - Semantics: 3x3 fixed-point matrix-vector multiply. Multiplies a 3x3 row-major
 *   matrix of shorts by a 3-element short vector, producing 3 int results shifted
 *   right by 12 (fixed-point scale).
 * - Signature: __fastcall (ecx=mat, edx=vec), 3rd arg on stack (out), ret 0x4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

void __fastcall t_458780(const short *mat, const short *vec, int *out)
{
    out[0] = ((int)mat[0] * (int)vec[0] + (int)mat[1] * (int)vec[1] + (int)mat[2] * (int)vec[2]) >> 12;
    out[1] = ((int)mat[3] * (int)vec[0] + (int)mat[4] * (int)vec[1] + (int)mat[5] * (int)vec[2]) >> 12;
    out[2] = ((int)mat[6] * (int)vec[0] + (int)mat[7] * (int)vec[1] + (int)mat[8] * (int)vec[2]) >> 12;
}
