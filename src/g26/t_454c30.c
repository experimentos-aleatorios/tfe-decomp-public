/*
 * probes/r_454c30/READABLE.c -- Clean C reconstruction of 0x00454c30
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454c30..0x00454cc0 (140 B code / 144 B span, TU 26).
 * - Semantics: Sets self->field7 = 0x80. Reads 4 signed shorts from p,
 *   clamps each to max 0x100, computes packed index (((a*16+b)*16+d)*16+c)
 *   where each component is (clamped+0x10)>>5, then stores
 *   (packed*32 + base) to self->field8.
 * - Calling convention: __fastcall (ecx=self, edx unused), 3 stack args
 *   (unused, base, p), ret 0xC.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), verify.py --plant PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

typedef struct S454c30 {
    unsigned char pad[7];
    unsigned char field7;
    unsigned int field8;
} S454c30;

typedef struct V4S16 {
    short v[4];
} V4S16;

void __fastcall t_454c30(S454c30 *self, int unused_edx, int unused_stack, int base, V4S16 *p)
{
    int a;
    int b;
    int d;
    int c;
    short s;

    self->field7 = 0x80;

    s = p->v[0];
    if (s < 0x100)
        a = s;
    else
        a = 0x100;
    a = (a + 0x10) >> 5;

    s = p->v[1];
    if (s < 0x100)
        b = s;
    else
        b = 0x100;
    b = (b + 0x10) >> 5;

    s = p->v[3];
    if (s < 0x100)
        d = s;
    else
        d = 0x100;
    d = (d + 0x10) >> 5;

    s = p->v[2];
    if (s < 0x100)
        c = s;
    else
        c = 0x100;
    c = (c + 0x10) >> 5;

    a = (((a << 4) + b) << 4) + d;
    a = (a << 4) + c;
    self->field8 = (a << 5) + base;
}
