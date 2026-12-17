/*
 * probes/r_46cae0/cand.c -- Clean C reconstruction of 0x0046cae0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046cae0..0x0046cbc8 (232 B code / 240 B span, TU 28).
 * - Semantics: returns a double for (sel, row) from a 0x110-stride per-row table.
 *   Returns 0.0 if row out of range, row object null, or sel > 4.
 *   sel 0/1: fn_46cbd0(field_40, 1/0). sel 2/3: fn_46cbd0(field_44, 1/0).
 *   sel 4: clamp ratio from field_48 / g_007a01a0[row], returning 1-ratio or 0.
 * - Globals: g_007a0150 count, g_0079f010 row ptr table, g_0079f050 stride 0x110,
 *   g_007a01a0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct {
    int a;
    int b;
    int c;
    unsigned char _pad[0x110 - 12];
} S_0079f050;

extern int g_007a0150;
extern int g_0079f010[];
extern int g_007a01a0[];
extern S_0079f050 g_0079f050[];
extern double g_004aa430;
extern float g_004aa438;
extern float g_004aa43c;

extern double __fastcall fn_46cbd0(int value, int flag);

double __fastcall t_46cae0(int sel, int row)
{
    int x;
    int y;

    if (row >= g_007a0150) return g_004aa430;
    if (g_0079f010[row] == 0) return g_004aa430;
    if ((unsigned int)sel > 4) return g_004aa430;

    switch (sel) {
    case 2:
        return fn_46cbd0(g_0079f050[row].b, 1);
    case 3:
        return fn_46cbd0(g_0079f050[row].b, 0);
    case 0:
        return fn_46cbd0(g_0079f050[row].a, 1);
    case 1:
        return fn_46cbd0(g_0079f050[row].a, 0);
    case 4:
        y = g_0079f050[row].c;
        x = g_007a01a0[row];
        if (y >= x) return (double)x;
        if ((float)y < g_004aa438) return g_004aa430;
        return g_004aa43c - (float)y / (float)x;
    }
    return g_004aa430;
}