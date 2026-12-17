/*
 * probes/r_47ba30/READABLE.c -- Clean C reconstruction of 0x0047ba30 (34 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047ba30..0x0047ba60 (TU 45, GAME).
 * - Semantics: If global int at 0x004c01c0 is >= 0, pass it to fn_47b460 and
 *   reset the global to -1. Always returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (48/48 B, 0 differing), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern int g_004c01c0;
extern void __cdecl fn_47b460(int value);

int t_47ba30(void)
{
    int value;

    value = g_004c01c0;
    if (value >= 0) {
        fn_47b460(value);
        g_004c01c0 = -1;
    }
    return 1;
}
