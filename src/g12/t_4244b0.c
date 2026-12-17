/*
 * src/g12/t_4244b0.c -- Clean C reconstruction of 0x004244b0 (64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004244b0..0x004244f0 (TU 12, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

/*
 * probes/r_4244b0/cand.c
 */

typedef struct Foo {
    short f0;          /* 0x00 */
    short pad2;        /* 0x02 */
    short f4;          /* 0x04 */
    short f6;          /* 0x06 */
    int   f8;          /* 0x08 */
    char  padC[0x34 - 0x0C]; /* 0x0C..0x33 */
    short f34;         /* 0x34 */
    short pad36;       /* 0x36 */
    short f38;         /* 0x38 */
    short pad3a;       /* 0x3a */
    short f3c;         /* 0x3c */
    short f3e;         /* 0x3e */
    int   f40;         /* 0x40 */
    int   f44;         /* 0x44 */
} Foo;

extern int g_004c6560;

void __fastcall t_4244b0(int unused, Foo *p, int unused2, int flag)
{
    if (flag != 0) {
        p->f8 = g_004c6560;
    } else {
        p->f8 = 0;
    }
    p->f0 = 0x19;
    p->f34 = 0;
    p->f6 = 0;
    p->f4 = 0;
    p->f3c = 0;
    p->f44 = 0;
    p->f40 = 0;
    p->f38 = 0;
    p->f3e = 0x20;
}
