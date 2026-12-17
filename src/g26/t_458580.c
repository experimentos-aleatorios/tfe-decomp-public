/*
 * src/g26/t_458580.c -- Clean C reconstruction of 0x00458580 (43 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458580..0x004585b0 (TU 26, GAME), __fastcall(src).
 * - Semantics: Copies a 3x3 array of 16-bit matrix entries into g_00546bf8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned short g_00546bf8[9];

void __fastcall t_458580(unsigned short *src)
{
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            g_00546bf8[i * 3 + j] = src[i * 3 + j];
        }
    }
}
