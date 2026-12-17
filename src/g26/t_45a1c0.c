/*
 * probes/r_45a1c0/READABLE.c -- Clean C reconstruction of 0x0045a1c0 (104 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a1c0..0x0045a230 (TU 26, GAME).
 * - Semantics: Clamps a signed 16-bit level to [0, 0x80], stores it in g_004b5e98.
 *   If the new value is below 0x20, calls fn_46c120() and reloads g_004b5e98.
 *   If the old value was below 0x20, the new value is above 0x20, and
 *   g_004b5dcc != -1, calls fn_46bfc0(g_004b5dcc, g_00534a00).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_004b5e98;
extern int g_004b5dcc;
extern int g_00534a00;

extern void __fastcall fn_46c120(void);
extern void __fastcall fn_46bfc0(int a, int b);

void __fastcall t_45a1c0(short val)
{
    int old;
    int v;

    old = g_004b5e98;
    if (val < 0) {
        val = 0;
    }
    if (val > 0x80) {
        val = 0x80;
    }

    v = (short)val;
    g_004b5e98 = v;

    if (v < 0x20) {
        fn_46c120();
        v = g_004b5e98;
    }

    if (old < 0x20 && v > 0x20) {
        if (g_004b5dcc != -1) {
            fn_46bfc0(g_004b5dcc, g_00534a00);
        }
    }
}
