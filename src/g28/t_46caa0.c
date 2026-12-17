/*
 * probes/r_46caa0/READABLE.c -- Clean C reconstruction of 0x0046caa0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046caa0..0x0046cae0 (58 B code / 64 B span, TU 28).
 * - Semantics: Tests whether a flag byte is set for (row, col). Returns 0 if
 *   row >= g_007a0150, if g_0079f010[row] is null, or if col > 0x7f.
 *   Otherwise returns 1 when g_0079f080[row * 0x110 + col] is nonzero, else 0.
 * - Globals: g_007a0150 (int row count), g_0079f010 (int[] row flags/pointers),
 *   g_0079f080 (unsigned char table, stride 0x110 bytes per row).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (0 differing), verify --plant PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

extern int g_007a0150;
extern int g_0079f010[];
extern unsigned char g_0079f080[];

int __fastcall t_46caa0(int col, int row)
{
    if (row < g_007a0150 && g_0079f010[row] != 0 && col <= 0x7f) {
        return g_0079f080[row * 0x110 + col] != 0;
    }
    return 0;
}
