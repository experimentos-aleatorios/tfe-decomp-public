/*
 * probes/r_45f270/cand.c -- Clean C reconstruction of 0x0045f270
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045f270..0x0045f2b8 (72 B code / 80 B span, TU 27).
 * - Semantics: Decodes an obfuscated float[2] pointer stored at *p (XOR 0xa5a5a5a5),
 *   converts both floats to ints, scales/modulates by globals g_004b5c78/g_004b5c7c,
 *   and packs the two results into a single 32-bit value written back to *p.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_004b5c78;
extern int g_004b5c7c;

void __fastcall t_45f270(int *p)
{
    float *q;
    int a;
    int b;
    unsigned int r1;
    unsigned int r2;

    q = (float *)(*p ^ 0xa5a5a5a5);
    a = (int)q[0];
    r1 = (unsigned int)(a * 320) / (unsigned int)g_004b5c78;

    q = (float *)(*p ^ 0xa5a5a5a5);
    b = (int)q[1];
    r2 = (unsigned int)(b * 240) / (unsigned int)g_004b5c7c;

    *p = (int)(r2 << 16);
    *p |= (int)r1;
}
