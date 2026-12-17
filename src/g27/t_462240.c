/*
 * probes/r_462240/READABLE.c -- Clean C reconstruction of 0x00462240 (32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462240..0x00462260 (TU 27, GAME).
 * - Semantics: If g_005db408 == 1, decrements the first dword of each 0x1c-byte
 *   entry in a 2000-entry array at 0x005db418.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct R462240Entry {
    int value;
    char pad4[0x18];
} R462240Entry; /* sizeof == 0x1c */

extern int g_005db408;
extern R462240Entry g_005db418[2000];

void __fastcall t_462240(void)
{
    if (g_005db408 == 1) {
        R462240Entry *p = g_005db418;
        int count = 2000;
        do {
            p->value--;
            p++;
            count--;
        } while (count != 0);
    }
}
