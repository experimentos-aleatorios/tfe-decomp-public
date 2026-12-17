/*
 * src/g12/t_422790.c -- Clean C reconstruction of 0x00422790 (48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422790..0x004227c0 (TU 12, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

/*
 * probes/r_422790/cand.c
 */
typedef struct S {
    unsigned char pad[0xfa];
    short a;
    short b;
} S;

int __fastcall t_422790(S *p)
{
    if ((p->a & 0x1f00) && (p->b & 0x1f00)) return 0;
    return 1;
}
