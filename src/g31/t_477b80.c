/*
 * probes/r_477b80/READABLE.c -- Clean C reconstruction of 0x00477b80 (32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477b80..0x00477ba0 (TU 31, GAME).
 * - Semantics: If g_007a1898 == 1, decrements the first dword of each of
 *   2000 stride-0x1c elements in the array at 0x007a18a8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct R477b80Entry {
    int field0;
    char pad4[0x18];
} R477b80Entry; /* sizeof == 0x1c */

extern int g_007a1898;
extern R477b80Entry g_007a18a8[2000];

void __fastcall t_477b80(void)
{
    R477b80Entry *p;
    int i;

    if (g_007a1898 == 1) {
        p = g_007a18a8;
        for (i = 2000; i != 0; i--) {
            p->field0--;
            p++;
        }
    }
}
