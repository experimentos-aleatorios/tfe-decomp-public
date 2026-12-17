/*
 * probes/r_458280/cand.c -- Clean C reconstruction of 0x00458280
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458280 (TU 26, 49 B code / 64 B span).
 * - Semantics: Stores table[index] to g_004b5dcc, sets g_00534a00 to
 *   (param == 1), then calls fn_46bfc0 if g_004b5e98 > 32. Returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

extern int g_004b5dcc;
extern int g_004b5e98;
extern int g_00534a00;
extern int __fastcall fn_46bfc0(int track, int count);

int __fastcall t_458280(int a, int *table, int index)
{
    int val = table[index];
    int flag = (a == 1);

    g_004b5dcc = val;
    g_00534a00 = flag;
    if (g_004b5e98 > 32)
        fn_46bfc0(g_004b5dcc, g_00534a00);
    return 0;
}
