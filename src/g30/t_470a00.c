/*
 * probes/r_470a00/READABLE.c -- Clean C reconstruction of 0x00470a00
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470a00..0x00470aef (TU 30, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Node {
    int f0;
    int f4;
    int f8;
} Node;

typedef struct State {
    int f[11];
    int field_2c;
} State;

extern char g_004c68d0;
extern int g_00510560;
extern char g_007a0884;
extern char g_007a0885;
extern char g_007a0886;
extern int g_007a09bc;
extern int g_007a0950;
extern int g_007a09b8;
extern void *g_00a86160;

extern int __fastcall fn_4582e0(void *this);
extern void __fastcall fn_45e1f0(void *a, void *b, int c, int d, int e, int f, int g, int h, int i);
extern void __fastcall fn_45e470(void *a, int b, int c, int d, int e, int f);
extern int __fastcall fn_4819d0(char a, char b, char c);
extern void __fastcall fn_4794d0(void);

int __fastcall t_470a00(void)
{
    fn_45e1f0((void *)g_007a09bc, g_00a86160, 0, 0,
              ((Node *)g_007a09bc)->f4 - 1,
              ((Node *)g_007a09bc)->f8 - 1,
              0, 0, 0);

    if (g_004c68d0 || g_00510560) {
        int v = fn_4819d0(g_007a0884, g_007a0885, g_007a0886);
        if (((State *)g_00a86160)->field_2c == 0x10)
            v &= 0xf7def7de;
        else
            v &= 0x7bde7bde;

        fn_45e470((void *)g_007a09bc, 0, 0,
                  ((Node *)g_007a09bc)->f4,
                  ((Node *)g_007a09bc)->f8,
                  v);
    }

    fn_4794d0();

    if (fn_4582e0((void *)0x70))
        g_007a0950 = 0;
    else if (fn_4582e0((void *)0x71))
        g_007a0950 = 1;
    else if (fn_4582e0((void *)0x72))
        g_007a0950 = 2;

    g_007a09b8 = (g_007a0950 != 2);
    return 1;
}
