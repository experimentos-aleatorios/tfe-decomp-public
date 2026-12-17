/*
 * probes/r_410c20/cand.c -- Clean C reconstruction of 0x00410c20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00410c20..0x00410c3c (28 B code / 32 B span).
 * - Semantics: Clears a byte flag at self+0x2ec, then clears bits 3-4
 *   (mask 0xe7) in byte +1 of 32 stride-0x7c records at 0x00a2fc56.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct {
    unsigned short a : 11;
    short b : 2;
    unsigned short c : 3;
    unsigned short pad[0x3d];
} TS;
extern TS g_00a2fc56[0x20];

void __fastcall t_410c20(void *self)
{
    TS *p = g_00a2fc56;
    int n = 0x20;

    ((unsigned char *)self)[0x2ec] = 0;
    do {
        p->b = 0;
        p++;
    } while (--n);
}
