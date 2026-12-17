/*
 * probes/r_41ac90/cand.c -- Clean C reconstruction of 0x0041ac90 (97 B / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041ac90..0x0041acff (TU 11, GAME).
 * - Semantics: computes rotated/scaled deltas from angle+scale, writes two
 *   shorts to output, returns (short)(0x1000 - fn_41ae90(...)).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern int __fastcall fn_41ae90(int dx, int dy);

extern int g_00a5c798;
extern int g_00a5c7a0;

short __fastcall t_41ac90(int scale, int angle, short *out)
{
    int s1;
    int s2;

    s1 = ((short)fn_40cff0(angle) * scale) >> 14;
    s2 = ((short)fn_40d010(angle) * scale) >> 14;

    out[0] = (short)((g_00a5c798 >> 8) + s2);
    out[2] = (short)(s1 - (g_00a5c7a0 >> 8));

    return (short)(0x1000 - fn_41ae90(s2, s1));
}
