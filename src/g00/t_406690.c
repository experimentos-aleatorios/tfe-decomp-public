/*
 * src/g00/t_406690.c -- Clean C reconstruction of 0x00406690 (50 B + 14 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406690..0x004066d0 (TU 0, GAME).
 * - Semantics: Selects one of two int arrays (0x00a6a320 if g_004c63ac != 0 else
 *   0x00a6a6a0), scans 12 int slots zeroing any that equal ecx (first __fastcall arg),
 *   then stores ecx into slot edx (second arg) of the selected array.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_004c63ac;
extern int g_00a6a320[];
extern int g_00a6a6a0[];

void __fastcall t_406690(int a, int b)
{
    int *base;
    int i;

    if (!g_004c63ac)
        base = g_00a6a6a0;
    else
        base = g_00a6a320;

    for (i = 0; i < 12; i++) {
        if (a == base[i])
            base[i] = 0;
    }
    base[b] = a;
}
