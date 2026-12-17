/*
 * probes/r_4585b0/READABLE.c -- Clean C reconstruction of 0x004585b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004585b0..0x004585da (43 B code / 48 B span, TU 26).
 * - Semantics: copies nine signed 16-bit words (a 3x3 grid) from the source
 *   array given in ECX into the destination matrix at 0x00546c18, one row
 *   of three words at a time.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, differing=0, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern short g_00546c18[9];

void __fastcall t_4585b0(short *src)
{
    int i, j;
    for (i = 0; i < 9; i += 3) {
        for (j = 0; j < 3; j++) {
            g_00546c18[i + j] = src[i + j];
        }
    }
}
