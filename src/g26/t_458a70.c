/*
 * probes/r_458a70/cand.c -- Clean C reconstruction of 0x00458a70 (73 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458a70..0x00458ac0 (TU 26, GAME).
 * - Semantics: Scales three columns of a 3x3 short matrix by three int scale
 *   factors: for col j in 0..2, m[0][j]=(m[0][j]*s[0])>>12,
 *   m[1][j]=(m[1][j]*s[1])>>12, m[2][j]=(m[2][j]*s[2])>>12.
 * - Signature: __fastcall, ecx = short matrix (3x3, row stride 6B), edx = int[3].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct { short c[9]; } Mat458;
typedef struct { int v[3]; } Sca458;

Mat458 *__fastcall t_458a70(Mat458 *m, Sca458 *s)
{
    int i;

    for (i = 0; i < 3; i++) {
        m->c[i] = (short)((m->c[i] * s->v[0]) >> 12);
        m->c[i + 3] = (short)((m->c[i + 3] * s->v[1]) >> 12);
        m->c[i + 6] = (short)((m->c[i + 6] * s->v[2]) >> 12);
    }
    return m;
}
