/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e580..0x0044e690 (268 B code / 272 B span, TU 25, GAME).
 * - Semantics: Builds a 3x3 rotation matrix (9 shorts) plus 4 zero dwords.
 * - Calling convention: __fastcall (ecx=out, edx=a1, stack: a2, a3).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
extern short __fastcall fn_40cff0(int angle);
extern short __fastcall fn_40d010(int angle);

void __fastcall t_44e580(short *out, int a1, int a2, int a3)
{
    int s1, s2, s3, c1, c3;
    int c2, t0, t1;

    s2 = fn_40cff0(a1);
    c1 = fn_40cff0(a2);
    c2 = fn_40cff0(a3);
    s1 = fn_40d010(a1);
    s3 = fn_40d010(a2);
    c3 = fn_40d010(a3);

    t0 = (c2 * c1) >> 16;
    t1 = (-c3) >> 2;
    out[0] = (short)t0;
    out[1] = (short)t1;
    out[2] = (short)((-(c2 * s3)) >> 16);
    out[4] = (short)((c2 * s2) >> 16);
    out[7] = (short)((c2 * s1) >> 16);
    out[3] = (short)(((((c1 * s2) >> 14) * c3) - (s3 * s1)) >> 16);
    out[6] = (short)(((((c1 * s1) >> 14) * c3) + (s3 * s2)) >> 16);
    out[5] = (short)((-((((s3 * s2) >> 14) * c3) + (c1 * s1))) >> 16);
    out[8] = (short)(((c1 * s2) - (((s3 * s1) >> 14) * c3)) >> 16);

    ((int *)out)[5] = 0;
    ((int *)out)[6] = 0;
    ((int *)out)[7] = 0;
}
