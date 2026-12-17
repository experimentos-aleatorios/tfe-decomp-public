/*
 * probes/r_41aa30/cand.c
 * PORT NOTES:
 * - Target: PC.EXE @ 0x0041aa30 (105 B code / 112 B span), GAME / TU 11.
 * - Semantics: interpolates three 16-bit coordinate pairs from a short array
 *   (6 shorts per entry: 3 start + 3 end) and writes results to output ints.
 * - Inputs: __fastcall(ecx = Obj*, edx = idx), 5 stack args (mult, div, out0, out1, out2).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
typedef struct Obj {
    char pad[0x18];
    short *arr;
} Obj;

int __fastcall t_41aa30(Obj *o, int idx, int mult, int div, int *out0, int *out1, int *out2)
{
    short *p = o->arr + idx * 3;
    int a = p[0];
    int x = p[6] - a;
    int b;
    int c;
    int d;

    x = x * mult / div;
    b = p[7];
    c = p[1];
    x += a;
    *out0 = x;
    x = b - c;
    x = x * mult / div;
    *out1 = x + c;
    d = p[2];
    x = p[8] - d;
    x = x * mult / div;
    *out2 = x + d;
    return 0;
}
