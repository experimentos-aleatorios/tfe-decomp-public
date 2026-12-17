/*
 * src/g26/t_4585e0.c -- Clean C reconstruction of 0x004585e0 (80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004585e0..0x00458630 (TU 26, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

/*
 * probes/r_4585e0/cand.c
 */

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

typedef struct Foo {
    Mat3x3s m;
    short pad;
    int a;
    int b;
    int c;
} Foo;

extern Mat3x3s g_546bd8;
extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;

void __fastcall t_4585e0(Foo *p)
{
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            ((short*)&g_546bd8)[i*3+j] = ((short*)&p->m)[i*3+j];
    g_00546c38 = p->a;
    g_00546c3c = p->b;
    g_00546c40 = p->c;
}
