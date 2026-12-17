/*
 * probes/r_40bd90/READABLE.c -- Clean C reconstruction of 0x0040bd90 (137 B code / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040bd90..0x0040be20 (TU 0, leaf function, 69 direct callers).
 * - Semantics: Fixed-point (Q12) multiply of a 3x3 short matrix by a 3-element short
 *   column vector.  Each output component is the arithmetic right-shift by 12 of
 *   the sum of three 16x16 -> 32-bit products; results are written as 32-bit ints.
 * - Inputs: ECX = const Mat3x3s *m (fastcall), EDX = const Vec3s *v (fastcall),
 *   stack arg = int *out (3 elements).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B, differing=0, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

typedef struct Vec3s {
    short x, y, z;
} Vec3s;

void __fastcall t_40bd90(Mat3x3s *m, Vec3s *v, int *out)
{
    int a, b, c;
    a = m->m02 * v->z;
    b = m->m01 * v->y;
    c = m->m00 * v->x;
    out[0] = (a + b + c) >> 12;

    a = m->m11 * v->y;
    b = m->m12 * v->z;
    c = m->m10 * v->x;
    out[1] = (a + b + c) >> 12;

    a = m->m21 * v->y;
    b = m->m22 * v->z;
    c = m->m20 * v->x;
    out[2] = (a + b + c) >> 12;
}
