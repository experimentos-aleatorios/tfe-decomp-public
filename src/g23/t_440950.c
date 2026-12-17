/*
 * probes/r_440950/READABLE.c -- Clean C reconstruction of 0x00440950
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00440950..0x004409e2 (146 B code / 160 B span, TU 23).
 * - Semantics: Computes an RGB color triple from globals g_00a3662c/d/e
 *   (decremented by 1) when g_004c6410 is set, otherwise uses black. Stores
 *   the triple into g_00a3719c->{r,g,b} at offsets +0x19..+0x1b. If
 *   g_00a2da50 is set, overrides the triple to white (0xff,0xff,0xff) before
 *   calling fn_458560(r, g, b).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct R440950Obj {
    unsigned char pad[0x19];
    unsigned char r;
    unsigned char g;
    unsigned char b;
} R440950Obj;

extern int g_004c6410;
extern unsigned char g_00a3662c;
extern unsigned char g_00a3662d;
extern unsigned char g_00a3662e;
extern R440950Obj *g_00a3719c;
extern int g_00a2da50;
extern void __fastcall fn_458560(int r, int g, int b);

void __fastcall t_440950(void)
{
    unsigned char c[3];

    if (g_004c6410 != 0) {
        c[0] = (unsigned char)(g_00a3662c - 1);
        c[1] = (unsigned char)(g_00a3662d - 1);
        c[2] = (unsigned char)(g_00a3662e - 1);
    } else {
        c[0] = 0;
        c[1] = 0;
        c[2] = 0;
    }

    g_00a3719c->r = c[0];
    g_00a3719c->g = c[1];
    g_00a3719c->b = c[2];

    if (g_00a2da50 != 0) {
        c[0] = 0xff;
        c[1] = 0xff;
        c[2] = 0xff;
    }

    fn_458560(c[0] & 0xff, c[1] & 0xff, c[2] & 0xff);
}
